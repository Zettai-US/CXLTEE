// Matched IVF-Flat candidate sets; native Faiss controls and explicit CXL
// offload.
#include <algorithm>
#include <cerrno>
#include <chrono>
#include <cmath>
#include <cstring>
#include <cuda_runtime_api.h>
#include <faiss/IndexFlat.h>
#include <faiss/IndexIVFFlat.h>
#include <faiss/clone_index.h>
#include <faiss/gpu/GpuDistance.h>
#include <faiss/gpu/GpuIndexIVFFlat.h>
#include <faiss/gpu/StandardGpuResources.h>
#include <faiss/index_io.h>
#include <fcntl.h>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <memory>
#include <numeric>
#include <omp.h>
#include <stdexcept>
#include <string>
#include <sys/mman.h>
#include <sys/resource.h>
#include <unistd.h>
#include <vector>

using faiss::idx_t;
using Clock = std::chrono::steady_clock;
double seconds(Clock::time_point a, Clock::time_point b) {
  return std::chrono::duration<double>(b - a).count();
}
void check(cudaError_t e) {
  if (e != cudaSuccess)
    throw std::runtime_error(cudaGetErrorString(e));
}
void require(bool ok, const char *why) {
  if (!ok)
    throw std::runtime_error(why);
}
uint64_t number(const std::string &path) {
  std::ifstream f(path);
  std::string x;
  f >> x;
  require(!x.empty(), "Cannot read topology");
  return std::stoull(x, nullptr, 0);
}
double tv(const timeval &t) { return t.tv_sec + t.tv_usec / 1e6; }
template <class T> struct Matrix {
  uint64_t n = 0, d = 0;
  std::vector<T> v;
  explicit Matrix(const std::string &name) {
    std::ifstream f(name, std::ios::binary);
    f.read((char *)&n, 8);
    f.read((char *)&d, 8);
    require(f.good() && n > 0 && n <= 1000000 && d > 0 && d <= 1024,
            "Invalid matrix header");
    v.resize(n * d);
    f.read((char *)v.data(), v.size() * sizeof(T));
    require(f.good(), "Truncated matrix");
  }
};
template <class T> void dump(const std::string &path, const std::vector<T> &v) {
  std::ofstream f(path, std::ios::binary);
  f.write((const char *)v.data(), v.size() * sizeof(T));
  require(f.good(), "Cannot write results");
}

struct Pool {
  void *ptr = nullptr;
  size_t bytes = 0, mapped = 0, pfn_samples = 0;
  int fd = -1;
  bool dax = false, registered = false;
  Pool(size_t size, bool use_dax, bool gpu) : bytes(size), dax(use_dax) {
    if (dax) {
      mapped = (size + (2 << 20) - 1) / (2 << 20) * (2 << 20);
      require(mapped <= number("/sys/bus/dax/devices/dax6.0/size"),
              "CXL capacity exceeded");
      fd = open("/dev/dax6.0", O_RDWR);
      require(fd >= 0, "Cannot open qualified DAX");
      ptr = mmap(nullptr, mapped, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
      require(ptr != MAP_FAILED, "DAX mmap failed");
      if (gpu) {
        check(cudaHostRegister(ptr, mapped, 0));
        registered = true;
      }
    } else {
      check(cudaMallocHost(&ptr, size));
    }
  }
  void verify() {
    if (!dax)
      return;
    uint64_t hpa = number("/sys/bus/dax/devices/dax6.0/resource");
    // pagemap only accepts reads aligned to eight bytes. A buffered ifstream
    // can request 8191 bytes and get EINVAL before returning any PFN.
    int pagemap_fd = open("/proc/self/pagemap", O_RDONLY | O_CLOEXEC);
    require(pagemap_fd >= 0, "Cannot open pagemap for physical-source check");
    const auto page_size = static_cast<uint64_t>(sysconf(_SC_PAGESIZE));
    for (size_t off = 0; off < mapped; off += (2 << 20)) {
      // The payload copy prefaulted every populated page. Padding is
      // prefaulted explicitly so every mapping sample is meaningful.
      volatile char x = ((volatile char *)ptr)[off];
      (void)x;
      uint64_t entry = 0;
      const auto position = ((uintptr_t(ptr) + off) / page_size) * 8;
      if (pread(pagemap_fd, &entry, sizeof(entry), position) != sizeof(entry)) {
        const auto why = std::string("Cannot read aligned pagemap entry: ") +
                         std::strerror(errno);
        close(pagemap_fd);
        throw std::runtime_error(why);
      }
      if (!(entry >> 63) ||
          (entry & ((1ULL << 55) - 1)) * page_size != hpa + off) {
        close(pagemap_fd);
        throw std::runtime_error("DAX PFN mismatch");
      }
      ++pfn_samples;
    }
    close(pagemap_fd);
  }
  ~Pool() {
    if (registered)
      cudaHostUnregister(ptr);
    if (dax) {
      if (ptr && ptr != MAP_FAILED)
        munmap(ptr, mapped);
      if (fd >= 0)
        close(fd);
    } else if (ptr)
      cudaFreeHost(ptr);
  }
};

struct BorrowedLists : faiss::ReadOnlyInvertedLists {
  const uint8_t *data;
  std::vector<size_t> offsets;
  std::vector<idx_t> ids;
  BorrowedLists(faiss::InvertedLists *original, Pool &pool)
      : ReadOnlyInvertedLists(original->nlist, original->code_size),
        data((uint8_t *)pool.ptr) {
    offsets.push_back(0);
    for (size_t l = 0; l < nlist; ++l)
      offsets.push_back(offsets.back() + original->list_size(l));
    ids.resize(offsets.back());
    for (size_t l = 0; l < nlist; ++l) {
      const auto *codes = original->get_codes(l);
      const auto *source_ids = original->get_ids(l);
      size_t n = original->list_size(l);
      if (n) {
        std::memcpy((uint8_t *)pool.ptr + offsets[l] * code_size, codes,
                    n * code_size);
        std::memcpy(ids.data() + offsets[l], source_ids, n * sizeof(idx_t));
      }
      original->release_codes(l, codes);
      original->release_ids(l, source_ids);
    }
  }
  size_t list_size(size_t l) const override {
    return offsets.at(l + 1) - offsets.at(l);
  }
  const uint8_t *get_codes(size_t l) const override {
    return data + offsets.at(l) * code_size;
  }
  const idx_t *get_ids(size_t l) const override {
    return ids.data() + offsets.at(l);
  }
};

struct DeviceBuffer {
  void *ptr = nullptr;
  size_t bytes = 0;
  explicit DeviceBuffer(size_t n) : bytes(n) { check(cudaMalloc(&ptr, n)); }
  ~DeviceBuffer() {
    if (ptr)
      cudaFree(ptr);
  }
};
struct PinnedBuffer {
  void *ptr = nullptr;
  size_t bytes = 0;
  explicit PinnedBuffer(size_t n) : bytes(n) { check(cudaMallocHost(&ptr, n)); }
  ~PinnedBuffer() {
    if (ptr)
      cudaFreeHost(ptr);
  }
};

int main(int argc, char **argv) {
  try {
    require(argc >= 4, "Usage: ann_bench prepare DATA INDEX | case DATA INDEX "
                       "MODE NPROBE BATCH CORES OUTPUT_PREFIX");
    std::string action = argv[1], data = argv[2], index_path = argv[3];
    std::cout << std::setprecision(12);
    if (action == "prepare") {
      omp_set_num_threads(2);
      Matrix<float> training(data + "/training.f32"), base(data + "/base.f32"),
          queries(data + "/queries.f32");
      require(base.d == 128 && base.n == 1000000 && training.d == 128,
              "Not SIFT1M");
      faiss::IndexFlatL2 quantizer(128);
      faiss::IndexIVFFlat index(&quantizer, 128, 1024);
      index.cp.seed = 20261114;
      index.cp.niter = 20;
      auto begin = Clock::now();
      index.train(training.n, training.v.data());
      double train_s = seconds(begin, Clock::now());
      begin = Clock::now();
      index.add(base.n, base.v.data());
      double add_s = seconds(begin, Clock::now());
      faiss::write_index(&index, index_path.c_str());
      faiss::IndexFlatL2 exact(128);
      exact.add(base.n, base.v.data());
      std::vector<float> d(16 * 10);
      std::vector<idx_t> ids(16 * 10);
      exact.search(16, queries.v.data(), 10, d.data(), ids.data());
      dump(data + "/exact16.ids", ids);
      dump(data + "/exact16.distances", d);
      std::cout << "{\"status\":\"INDEX_READY\",\"nlist\":1024,\"train_s\":"
                << train_s << ",\"add_s\":" << add_s << "}" << std::endl;
      return 0;
    }
    require(argc == 9 && action == "case", "Invalid case arguments");
    std::string mode = argv[4], prefix = argv[8];
    int nprobe = std::stoi(argv[5]), batch = std::stoi(argv[6]),
        cores = std::stoi(argv[7]);
    require(nprobe > 0 && nprobe <= 1024 && batch > 0 && cores > 0,
            "Invalid parameters");
    omp_set_num_threads(cores);
    bool cpu = mode == "cpu_dram" || mode == "cpu_cxl",
         native = mode == "gpu_native", bounce = mode == "cxl_bounce";
    bool dax = mode == "cpu_cxl" || mode == "cxl_direct" || bounce;
    bool offload = mode == "dram_offload" || mode == "cxl_direct" || bounce;
    require(cpu || native || offload, "Unknown mode");
    std::unique_ptr<Pool> pool; // Outlives borrowed index storage.
    std::unique_ptr<faiss::gpu::StandardGpuResources> resources;
    std::unique_ptr<faiss::IndexIVFFlat> index(
        dynamic_cast<faiss::IndexIVFFlat *>(
            faiss::read_index(index_path.c_str())));
    require(index && index->d == 128 && index->ntotal == 1000000 &&
                index->nlist == 1024,
            "Wrong IVF index");
    index->nprobe = nprobe;
    std::unique_ptr<faiss::gpu::GpuIndexIVFFlat> gpu;
    std::unique_ptr<faiss::Index> native_coarse;
    if (!cpu) {
      check(cudaSetDeviceFlags(cudaDeviceScheduleBlockingSync));
      resources = std::make_unique<faiss::gpu::StandardGpuResources>();
      resources->setTempMemory(64 << 20);
      resources->setPinnedMemory(2 << 20);
      resources->setDefaultNullStreamAllDevices();
      resources->getResources()->initializeForDevice(0);
    }
    size_t index_bytes = size_t(index->ntotal) * index->d * sizeof(float),
           max_candidates = 0;
    if (native) {
      native_coarse.reset(faiss::clone_index(index->quantizer));
      gpu = std::make_unique<faiss::gpu::GpuIndexIVFFlat>(resources.get(),
                                                          index.get());
      gpu->nprobe = nprobe;
      index.reset();
    } else if (dax || offload) {
      pool = std::make_unique<Pool>(index_bytes, dax, !cpu);
      auto *lists = new BorrowedLists(index->invlists, *pool);
      index->replace_invlists(lists, true);
      pool->verify();
    }
    if (offload) {
      std::vector<size_t> sizes;
      for (size_t l = 0; l < index->nlist; ++l)
        sizes.push_back(index->invlists->list_size(l));
      std::sort(sizes.rbegin(), sizes.rend());
      max_candidates =
          std::accumulate(sizes.begin(), sizes.begin() + nprobe, size_t(0));
    }
    std::unique_ptr<DeviceBuffer> vectors, queries_gpu, out_dist, out_ids;
    std::unique_ptr<PinnedBuffer> staging, query_pin, dist_pin, ids_pin;
    if (offload) {
      vectors = std::make_unique<DeviceBuffer>(max_candidates * 128 * 4);
      queries_gpu = std::make_unique<DeviceBuffer>(batch * 128 * 4);
      out_dist = std::make_unique<DeviceBuffer>(10 * 4);
      out_ids = std::make_unique<DeviceBuffer>(10 * 8);
      query_pin = std::make_unique<PinnedBuffer>(batch * 128 * 4);
      dist_pin = std::make_unique<PinnedBuffer>(10 * 4);
      ids_pin = std::make_unique<PinnedBuffer>(10 * 8);
      if (bounce)
        staging = std::make_unique<PinnedBuffer>(vectors->bytes);
    }
    Matrix<float> queries(data + "/queries.f32");
    require(queries.n == 1024 && queries.d == 128, "Wrong query set");
    std::vector<float> result_d(queries.n * 10), coarse_d(batch * nprobe);
    std::vector<idx_t> result_i(queries.n * 10), assign(batch * nprobe),
        candidate_ids(max_candidates);
    if (!cpu)
      check(cudaDeviceSynchronize());
    std::cout << "{\"event\":\"ready\",\"mode\":\"" << mode
              << "\",\"nprobe\":" << nprobe << ",\"batch\":" << batch
              << ",\"cores\":" << cores
              << ",\"queries\":1024,\"dimension\":128,\"nlist\":1024,\"index_"
                 "vector_bytes\":"
              << index_bytes
              << ",\"cxl_mapping_bytes\":" << (dax ? pool->mapped : 0)
              << ",\"physical_pfn_samples\":" << (dax ? pool->pfn_samples : 0)
              << ",\"pinned_staging_bytes\":" << (staging ? staging->bytes : 0)
              << ",\"pinned_dram_index_bytes\":"
              << (mode == "dram_offload" ? index_bytes : 0)
              << ",\"pinned_query_result_bytes\":"
              << (offload ? batch * 128 * 4 + 10 * 12 : 0)
              << ",\"gpu_candidate_capacity_bytes\":"
              << (vectors ? vectors->bytes : 0)
              << ",\"faiss_gpu_temp_pool_bytes\":" << (cpu ? 0 : 64 << 20)
              << ",\"faiss_host_transfer_pool_bytes\":" << (cpu ? 0 : 2 << 20)
              << ",\"max_candidates\":" << max_candidates << "}" << std::endl;
    std::string command;
    int repetition = -1;
    while (std::getline(std::cin, command) && command == "run") {
      std::vector<double> latency;
      latency.reserve((queries.n + batch - 1) / batch);
      uint64_t h2d = 0, copied = 0, candidates_scanned = 0;
      double copy_s = 0;
      rusage before{}, after{};
      getrusage(RUSAGE_SELF, &before);
      auto start = Clock::now();
      for (size_t begin = 0; begin < queries.n; begin += batch) {
        size_t count = std::min(size_t(batch), queries.n - begin);
        auto tb = Clock::now();
        if (cpu)
          index->search(count, queries.v.data() + begin * 128, 10,
                        result_d.data() + begin * 10,
                        result_i.data() + begin * 10);
        else if (native) {
          native_coarse->search(count, queries.v.data() + begin * 128, nprobe,
                                coarse_d.data(), assign.data());
          gpu->search_preassigned(count, queries.v.data() + begin * 128, 10,
                                  assign.data(), coarse_d.data(),
                                  result_d.data() + begin * 10,
                                  result_i.data() + begin * 10, false);
          check(cudaDeviceSynchronize());
        } else {
          index->quantizer->search(count, queries.v.data() + begin * 128,
                                   nprobe, coarse_d.data(), assign.data());
          std::memcpy(query_pin->ptr, queries.v.data() + begin * 128,
                      count * 128 * 4);
          check(cudaMemcpyAsync(queries_gpu->ptr, query_pin->ptr,
                                count * 128 * 4, cudaMemcpyHostToDevice, 0));
          for (size_t q = 0; q < count; ++q) {
            size_t offset = 0;
            for (int j = 0; j < nprobe; ++j) {
              idx_t l = assign[q * nprobe + j];
              require(l >= 0 && l < 1024, "Invalid list assignment");
              size_t n = index->invlists->list_size(l), bytes = n * 128 * 4;
              const uint8_t *source = index->invlists->get_codes(l);
              if (bounce) {
                auto t = Clock::now();
                std::memcpy((char *)staging->ptr + offset * 128 * 4, source,
                            bytes);
                copy_s += seconds(t, Clock::now());
                source = (uint8_t *)staging->ptr + offset * 128 * 4;
                copied += bytes;
              }
              if (bytes)
                check(cudaMemcpyAsync((char *)vectors->ptr + offset * 128 * 4,
                                      source, bytes, cudaMemcpyHostToDevice,
                                      0));
              const idx_t *ids = index->invlists->get_ids(l);
              if (n)
                std::memcpy(candidate_ids.data() + offset, ids,
                            n * sizeof(idx_t));
              index->invlists->release_codes(l, index->invlists->get_codes(l));
              index->invlists->release_ids(l, ids);
              offset += n;
              h2d += bytes;
            }
            require(offset >= 10 && offset <= max_candidates,
                    "Invalid candidate capacity");
            candidates_scanned += offset;
            faiss::gpu::GpuDistanceParams params;
            params.metric = faiss::METRIC_L2;
            params.k = 10;
            params.dims = 128;
            params.vectors = vectors->ptr;
            params.numVectors = offset;
            params.queries = (float *)queries_gpu->ptr + q * 128;
            params.numQueries = 1;
            params.outDistances = (float *)out_dist->ptr;
            params.outIndices = out_ids->ptr;
            params.device = 0;
            faiss::gpu::bfKnn(resources.get(), params);
            check(cudaMemcpyAsync(dist_pin->ptr, out_dist->ptr, 10 * 4,
                                  cudaMemcpyDeviceToHost, 0));
            check(cudaMemcpyAsync(ids_pin->ptr, out_ids->ptr, 10 * 8,
                                  cudaMemcpyDeviceToHost, 0));
            check(cudaStreamSynchronize(0));
            for (int k = 0; k < 10; ++k) {
              idx_t id = ((idx_t *)ids_pin->ptr)[k];
              require(id >= 0 && size_t(id) < offset,
                      "Invalid GPU candidate ID");
              result_i[(begin + q) * 10 + k] = candidate_ids[id];
              result_d[(begin + q) * 10 + k] = ((float *)dist_pin->ptr)[k];
            }
          }
        }
        latency.push_back(1000 * seconds(tb, Clock::now()));
      }
      double wall = seconds(start, Clock::now());
      getrusage(RUSAGE_SELF, &after);
      // Binary outputs and correctness validation are outside timing.
      dump(prefix + "-" + std::to_string(repetition) + ".ids", result_i);
      dump(prefix + "-" + std::to_string(repetition) + ".distances", result_d);
      size_t faiss_memory = 0;
      if (resources)
        for (auto &device : resources->getMemoryInfo())
          for (auto &entry : device.second)
            faiss_memory += entry.second.second;
      std::cout << "{\"event\":\"sample\",\"repeat\":" << repetition
                << ",\"wall_s\":" << wall << ",\"cpu_user_s\":"
                << tv(after.ru_utime) - tv(before.ru_utime)
                << ",\"cpu_system_s\":"
                << tv(after.ru_stime) - tv(before.ru_stime)
                << ",\"index_payload_h2d_bytes\":" << h2d
                << ",\"explicit_cpu_index_copy_bytes\":" << copied
                << ",\"copy_wall_s\":" << copy_s
                << ",\"explicit_query_h2d_bytes\":"
                << (offload ? queries.n * 128 * 4 : 0)
                << ",\"explicit_result_d2h_bytes\":"
                << (offload ? queries.n * 10 * 12 : 0)
                << ",\"candidates_scanned\":" << candidates_scanned
                << ",\"faiss_gpu_allocated_after_search_bytes\":"
                << faiss_memory << ",\"gpu_owned_buffer_bytes\":"
                << (vectors ? vectors->bytes + queries_gpu->bytes +
                                  out_dist->bytes + out_ids->bytes
                            : 0)
                << ",\"query_batches_ms\":[";
      for (size_t i = 0; i < latency.size(); ++i) {
        if (i)
          std::cout << ',';
        std::cout << latency[i];
      }
      std::cout << "]}" << std::endl;
      ++repetition;
    }
    return 0;
  } catch (const std::exception &e) {
    std::cerr << "ANN_ERROR: " << e.what() << std::endl;
    return 1;
  }
}
