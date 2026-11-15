// Run only after fresh CC ON attestation admission. Never changes CC/Ready.
#include <cuda_runtime.h>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#define OK(x) do { cudaError_t e=(x); if(e!=cudaSuccess){std::fprintf(stderr,"%s: %s\n",#x,cudaGetErrorString(e));return 2;} } while(0)
__global__ void transform(uint32_t* out,const uint32_t* in,size_t n,uint32_t salt){
 size_t i=blockIdx.x*blockDim.x+threadIdx.x;
 if(i<n)out[i]=in[i]*1664525u+salt;
}
int main(){
 int count=0;OK(cudaGetDeviceCount(&count));if(count!=1)return 3;
 OK(cudaSetDevice(0));cudaDeviceProp prop;OK(cudaGetDeviceProperties(&prop,0));
 const unsigned char wanted[16]={0xf0,0x7e,0xa2,0xdf,0x1b,0x6f,0x9a,0x02,0xb5,0x34,0x50,0x90,0xab,0xf3,0xc1,0x74};
 if(std::memcmp(prop.uuid.bytes,wanted,16)){std::fprintf(stderr,"GPU UUID mismatch\n");return 4;}
 constexpr size_t bytes=16*1024*1024,n=bytes/sizeof(uint32_t);
 uint32_t *in,*out,*di,*doo;
 OK(cudaMallocHost(&in,bytes));OK(cudaMallocHost(&out,bytes));OK(cudaMalloc(&di,bytes));OK(cudaMalloc(&doo,bytes));
 unsigned rounds=0;auto start=std::chrono::steady_clock::now();
 do {
  uint32_t salt=0x9e3779b9u+rounds;
  for(size_t i=0;i<n;++i)in[i]=(uint32_t)i^salt;
  OK(cudaMemcpy(di,in,bytes,cudaMemcpyHostToDevice));
  transform<<<(n+255)/256,256>>>(doo,di,n,salt);OK(cudaGetLastError());OK(cudaDeviceSynchronize());
  OK(cudaMemcpy(out,doo,bytes,cudaMemcpyDeviceToHost));
  for(size_t i=0;i<n;++i)if(out[i]!=in[i]*1664525u+salt){std::fprintf(stderr,"Mismatch round %u offset %zu\n",rounds,i);return 5;}
  ++rounds;
 }while(rounds<64 || std::chrono::duration<double>(std::chrono::steady_clock::now()-start).count()<30);
 double seconds=std::chrono::duration<double>(std::chrono::steady_clock::now()-start).count();
 OK(cudaFree(di));OK(cudaFree(doo));OK(cudaFreeHost(in));OK(cudaFreeHost(out));
 std::printf("{\"result\":\"COMPUTE_AND_COPY_PASS\",\"rounds\":%u,\"bytes_each_direction_per_round\":%zu,\"seconds\":%.3f}\n",rounds,bytes,seconds);
 return 0;
}
