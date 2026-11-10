#include "rv64_fixture.h"
#include <string.h>
typedef struct { const uint8_t *request,*response;size_t request_len,response_len;int status; } message_t;
typedef struct { const message_t *messages;size_t count,begin,data,commit;int admitted; } scenario_t;
#include "rv64_vectors.h"
static uint8_t request[CC_RESPONDER_BUF_LEN],response[CC_RESPONDER_BUF_LEN];
extern uint8_t __stack_bottom[],__stack_top[],__bss_end[];
static void write_text(const char *text,size_t len)
{
    register long a0 __asm__("a0")=1;
    register const char *a1 __asm__("a1")=text;
    register size_t a2 __asm__("a2")=len;
    register long a7 __asm__("a7")=64;
    __asm__ volatile("ecall":"+r"(a0):"r"(a1),"r"(a2),"r"(a7):"memory");
}
static void number(const char *label,size_t n)
{
    char digits[32];size_t k=sizeof digits;digits[--k]='\n';
    do{digits[--k]=(char)('0'+n%10);n/=10;}while(n);
    write_text(label,strlen(label));write_text(digits+k,sizeof digits-k);
}
static int zero(const void *p,size_t n)
{ const uint8_t *b=p;uint8_t v=0;for(size_t i=0;i<n;++i)v|=b[i];return !v; }
static int replay(const scenario_t *s,int production,int mutation)
{
    if(rv_fixture_reset(TEST_ROOT,sizeof TEST_ROOT,production))return 10;
    for(size_t i=0;i<s->count;++i){
        const message_t *m=&s->messages[i];
        if(m->request_len>sizeof request || m->response_len>sizeof response)return 11;
        memcpy(request,m->request,m->request_len);memset(response,0x58,sizeof response);
        size_t len=sizeof response,n=m->request_len;
        if(mutation==1 && i==s->begin)request[n-1]^=1;
        if(mutation==2 && i==s->begin)--n;
        int status=rv_fixture_exchange(request,n,response,&len);
        int expected=m->status;
        if((mutation==1 || mutation==2) && i==s->begin)expected=TD_ENROLL_ERR_TRANSPORT;
        if(production && i==s->commit)expected=TD_ENROLL_ERR_ADMISSION;
        if(status!=expected){number("unexpected_status=",(size_t)status);number("message=",i);return 12;}
        if(status){
            if(len || !zero(response,TD_ENROLL_REPLY_CAPACITY) || !rv_fixture_erased())return 13;
            return 0;
        }
        if(len!=m->response_len || memcmp(response,m->response,len))return 14;
        if(mutation==3 && i==s->data){
            len=sizeof response;
            if(rv_fixture_exchange(request,n,response,&len)!=TD_ENROLL_ERR_TRANSPORT ||
                len || !zero(response,TD_ENROLL_REPLY_CAPACITY) || !rv_fixture_erased())return 15;
            return 0;
        }
    }
    if(!s->admitted || production || mutation)return 16;
    if(rv_fixture_phase()!=TD_ENROLL_ADMITTED || !rv_fixture_clean_proof() || !rv_fixture_alias())return 17;
    if(rv_fixture_expire()!=TD_ENROLL_ERR_ADMISSION || !rv_fixture_erased())return 18;
    rv_fixture_close();return 0;
}
int main(void)
{
    for(size_t i=0;i<sizeof SCENARIOS/sizeof SCENARIOS[0];++i){
        int s=replay(&SCENARIOS[i],0,0);if(s){number("scenario=",i);return s;}
    }
    int s=replay(&SCENARIOS[0],1,0);if(s)return s;
    for(int mutation=1;mutation<=3;++mutation){s=replay(&SCENARIOS[0],0,mutation);if(s)return s;}
    size_t untouched=0;
    while(__stack_bottom+untouched<__stack_top && __stack_bottom[untouched]==0xa5)++untouched;
    number("observed_stack_touched_bytes=",(size_t)(__stack_top-__stack_bottom)-untouched);
    number("mutable_static_bytes=",(size_t)(__bss_end-(uint8_t *)(uintptr_t)UINT64_C(0x80080000)));
    write_text("RV64 encrypted enrollment replay PASS\n",38);
    return 0;
}
