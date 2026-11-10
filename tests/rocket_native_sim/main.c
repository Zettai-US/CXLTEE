/* DIRECT_SIM_FIXTURE_BOOT. Public keys/nonces/header in private modeled RAM.
 * No Stage0/Stage1, signed runtime, TD identity, GPU or deployment authority. */
#include "native_control.h"
#include "fixture.h"
static volatile uint32_t *const mailbox=(volatile uint32_t *)UINT64_C(0x47ffc1000);
static int cancel_flag;
static int cancelled(void *ctx) { (void)ctx; return cancel_flag; }
static void report(unsigned word,uint32_t value) { mailbox[word]=value; __asm__ volatile("fence iorw,iorw":::"memory"); }
static void fail(unsigned stage,unsigned status) { report(1,status);report(2,stage);report(0,0xbad);for(;;)__asm__ volatile("wfi"); }
static void check(unsigned stage,cxltee_native_status_t got,cxltee_native_status_t expected) { if(got!=expected)fail(stage,got); }
int main(void) {
 unsigned mode=mailbox[3];
 cxltee_native_io_t io=cxltee_native_riscv_io(0,16,cancelled);
 cxltee_native_reservation_t r={0};
 cxltee_native_result_t result={0};
 report(0,1);
 check(1,cxltee_native_install(&io,UINT64_C(0x100000009),42,fixture_k2),CXLTEE_NATIVE_OK);
 io.mmio.max_polls=2000000;
 report(0,2);
 r.generation=UINT64_C(0x100000009);r.session=42;r.reservation=UINT64_C(0x200000001);
 r.input_address=0x10000;r.cipher_address=0x24000;r.tag_address=0x25000;r.length=4096;
 for(unsigned i=0;i<12;i++)r.nonce[i]=fixture_nonce[i];
 for(unsigned i=0;i<32;i++)r.k1[i]=fixture_k1[i];
 for(unsigned i=0;i<128;i++)r.header[i]=fixture_header[i];
 check(2,cxltee_native_reserve(&io,&r),CXLTEE_NATIVE_QUEUED);
 report(0,3);
 if(mode==2) {
  io.mmio.max_polls=16;
  check(3,cxltee_native_wait_result(&io,r.reservation,&result),CXLTEE_NATIVE_TIMEOUT);
  report(0,4);cancel_flag=1;
  check(4,cxltee_native_wait_result(&io,r.reservation,&result),CXLTEE_NATIVE_CANCELLED);
  report(1,CXLTEE_NATIVE_CANCELLED);report(0,7);
  /* Keep ownership: neither ACK nor release follows timeout/cancellation. */
  for(;;)__asm__ volatile("wfi");
 }
 if(mode==3) {
  check(11,cxltee_native_wait_result(&io,r.reservation,&result),CXLTEE_NATIVE_QUARANTINED);
  check(12,cxltee_native_revoke(&io),CXLTEE_NATIVE_OK);
  report(1,CXLTEE_NATIVE_QUARANTINED);report(0,8);
  for(;;)__asm__ volatile("wfi");
 }
 check(5,cxltee_native_wait_result(&io,r.reservation,&result),CXLTEE_NATIVE_OK);
 if(result.reservation!=r.reservation || (!!result.success != (mode==0)))fail(6,result.error);
 report(1,result.error);report(2,(uint32_t)result.reservation);report(4,(uint32_t)(result.reservation>>32));
 /* Mismatched ACK must not clear the retained hardware result. */
 check(7,cxltee_native_ack_result(&io,r.reservation+1),CXLTEE_NATIVE_RESULT_MISMATCH);
 check(8,cxltee_native_ack_result(&io,r.reservation),CXLTEE_NATIVE_OK);
 check(9,cxltee_native_ack_result(&io,r.reservation),CXLTEE_NATIVE_RESULT_PENDING);
 if(mode!=0)check(10,cxltee_native_revoke(&io),CXLTEE_NATIVE_OK);
 report(0,mode==0?5:6);
 for(;;)__asm__ volatile("wfi");
}
