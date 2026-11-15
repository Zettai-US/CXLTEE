/* Hardware page-table preflight: exact idle GPU binding, no attachment or DMA submission. */
#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <linux/iommufd.h>
#include <linux/vfio.h>
#include <stdint.h>
#include <stdio.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/sysmacros.h>
#include <unistd.h>
int main(void) {
 const size_t length=2U<<20;
 int d=-1,i=-1,v=-1,rc=1;void *reservation=MAP_FAILED;struct stat st;
 d=open("/dev/dax6.0",O_RDONLY|O_CLOEXEC);if(d<0){perror("open dax");goto out;}
 if(fstat(d,&st)||!S_ISCHR(st.st_mode)||major(st.st_rdev)!=249||minor(st.st_rdev)!=0)goto out;
 i=open("/dev/iommu",O_RDWR|O_CLOEXEC);if(i<0){perror("open iommu");goto out;}
 struct iommu_ioas_alloc a={.size=sizeof(a)};
 if(ioctl(i,IOMMU_IOAS_ALLOC,&a)){perror("alloc");goto out;}
 v=open("/dev/vfio/devices/vfio0",O_RDWR|O_CLOEXEC);if(v<0){perror("open vfio");goto out;}
 struct vfio_device_bind_iommufd bind={.argsz=sizeof(bind),.iommufd=i};
 if(ioctl(v,VFIO_DEVICE_BIND_IOMMUFD,&bind)){perror("bind");goto out;}
 struct iommu_hwpt_alloc hw={.size=sizeof(hw),.dev_id=bind.out_devid,.pt_id=a.out_ioas_id};
 if(ioctl(i,IOMMU_HWPT_ALLOC,&hw)){perror("alloc hwpt");goto out;}
 struct iommu_ioas_map_file f={.size=sizeof(f),.flags=IOMMU_IOAS_MAP_FIXED_IOVA|IOMMU_IOAS_MAP_READABLE,.ioas_id=a.out_ioas_id,.fd=d,.length=length,.iova=0x6400000000ULL};
 errno=0;int file_rc=ioctl(i,IOMMU_IOAS_MAP_FILE,&f),file_errno=errno;
 if(!file_rc){struct iommu_ioas_unmap u={.size=sizeof(u),.ioas_id=a.out_ioas_id,.iova=f.iova,.length=length};if(ioctl(i,IOMMU_IOAS_UNMAP,&u))goto out;}
 reservation=mmap(NULL,length*2,PROT_NONE,MAP_PRIVATE|MAP_ANONYMOUS,-1,0);if(reservation==MAP_FAILED)goto out;
 uintptr_t aligned=((uintptr_t)reservation+length-1)&~(length-1);
 void *mapping=mmap((void*)aligned,length,PROT_READ,MAP_SHARED|MAP_FIXED,d,0);if(mapping==MAP_FAILED){perror("mmap dax");goto out;}
 struct iommu_ioas_map m={.size=sizeof(m),.flags=IOMMU_IOAS_MAP_FIXED_IOVA|IOMMU_IOAS_MAP_READABLE,.ioas_id=a.out_ioas_id,.user_va=(uintptr_t)mapping,.length=length,.iova=0x6400000000ULL};
 errno=0;int hva_rc=ioctl(i,IOMMU_IOAS_MAP,&m),hva_errno=errno;
 if(!hva_rc){struct iommu_ioas_unmap u={.size=sizeof(u),.ioas_id=a.out_ioas_id,.iova=m.iova,.length=length};if(ioctl(i,IOMMU_IOAS_UNMAP,&u))goto out;}
 printf("{\"scope\":\"GPU-compatible hardware page table; no attached device or DMA submission\",\"size_bytes\":%zu,\"map_file_return\":%d,\"map_file_errno\":%d,\"map_hva_return\":%d,\"map_hva_errno\":%d,\"payload_access_requested\":false,\"gpu_dma_proven\":false}\n",length,file_rc,file_errno,hva_rc,hva_errno);
 rc=0;
 out:if(v>=0)close(v);if(i>=0)close(i);if(reservation!=MAP_FAILED)munmap(reservation,length*2);if(d>=0)close(d);return rc;
}
