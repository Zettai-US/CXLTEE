#include "cc_nv_spdm_transport.h"

static int valid(cc_spdm_transport_type_t type)
{ return type==CC_SPDM_TRANSPORT_NORMAL || type==CC_SPDM_TRANSPORT_SECURED || type==CC_SPDM_TRANSPORT_APPLICATION; }
static uint32_t get(const uint8_t *p)
{ return (uint32_t)p[0]|((uint32_t)p[1]<<8)|((uint32_t)p[2]<<16)|((uint32_t)p[3]<<24); }
static void put(uint8_t *p,uint32_t v)
{ for(unsigned i=0;i<4;++i)p[i]=(uint8_t)(v>>(8*i)); }
static int overlap(const void *a,size_t n,const void *b,size_t m)
{
    if(!a || !b || !n || !m)return 0;
    uintptr_t x=(uintptr_t)a,y=(uintptr_t)b;return x>=y?x-y<m:y-x<n;
}
cc_status_t cc_nv_spdm_header(cc_spdm_transport_type_t type,size_t n,uint8_t out[12])
{
    if(!out)return CC_ERR_NULL;
    for(unsigned i=0;i<12;++i)out[i]=0;
    if(!valid(type))return CC_ERR_UNSUPPORTED;
    if(!n || n>CC_NV_SPDM_MAX_PAYLOAD)return CC_ERR_SIZE;
    put(out,(uint32_t)type);put(out+4,(uint32_t)n);put(out+8,CC_NV_SPDM_VERSION);return CC_OK;
}
cc_status_t cc_nv_spdm_parse(const uint8_t *frame,size_t n,
    cc_spdm_transport_type_t expected,cc_nv_spdm_view_t *out)
{
    if(!out)return CC_ERR_NULL;
    if(overlap(frame,n?n:1,out,sizeof(*out)))return CC_ERR_UNSUPPORTED;
    out->payload=NULL;out->length=0;
    if(!frame)return CC_ERR_NULL;
    if(!valid(expected))return CC_ERR_UNSUPPORTED;
    if(n<=CC_NV_SPDM_HEADER_BYTES || n>CC_NV_SPDM_MAX_FRAME)return CC_ERR_SIZE;
    uint32_t kind=get(frame),len=get(frame+4),version=get(frame+8);
    if(kind>2 || version!=CC_NV_SPDM_VERSION)return CC_ERR_UNSUPPORTED;
    if(!len || len>CC_NV_SPDM_MAX_PAYLOAD || n!=CC_NV_SPDM_HEADER_BYTES+(size_t)len)return CC_ERR_SIZE;
    if(kind!=(uint32_t)expected)return CC_ERR_AUTH;
    out->payload=frame+CC_NV_SPDM_HEADER_BYTES;out->length=len;return CC_OK;
}
