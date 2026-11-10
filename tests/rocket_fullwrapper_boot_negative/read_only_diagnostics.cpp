// SIM ONLY: read-only instrumentation of the exact already-built full-wrapper model.
// No model fields or DUT inputs are written. This diagnostic never reports acceptance.
#include "Vtb_fullwrapper_default_negative.h"
#include "Vtb_fullwrapper_default_negative___024root.h"
#include "verilated.h"
#include <cstdio>
#define DUT(field) r->tb_fullwrapper_default_negative__DOT__dut__DOT__##field
int main(int argc,char**argv) {
 VerilatedContext ctx;ctx.commandArgs(argc,argv);
 Vtb_fullwrapper_default_negative top(&ctx);
 auto*r=top.rootp;unsigned previous_cycle=0;
 while(!ctx.gotFinish()) {
  top.eval();unsigned c=r->tb_fullwrapper_default_negative__DOT__cycle;
  if(c!=previous_cycle) {
   previous_cycle=c;
   if((c>=1058&&c<=1072)||c==1000||c==2000)
    std::printf("READ_ONLY cycle=%u retired=%u state=%u wideAR=%u/%u addr=%llx adapter_state=%u narrowAR=%u target_ready=%u SOURCE_ready=%u narrow_addr=%llx boot_active=%u target_Rvalid=%u wide_Rvalid=%u route=%u\n",c,r->tb_fullwrapper_default_negative__DOT__retired,DUT(secure_boot_state),DUT(rocket_ar_valid),DUT(rocket_ar_ready),(unsigned long long)DUT(rocket_ar_addr),DUT(u_private_cacheline_adapter__DOT__read_state),DUT(private_ar_valid),DUT(private_ar_ready_target),DUT(private_ar_ready),(unsigned long long)DUT(u_private_cacheline_adapter__DOT__read_addr),DUT(boot_read_active),DUT(private_r_valid_target),DUT(private_r_valid),DUT(private_read_route));
   if(c==2000) {std::puts("READ_ONLY_DIAGNOSTIC_STOP_NO_ACCEPTANCE");top.final();return 2;}
  }
  if(!top.eventsPending())break;
  ctx.timeInc(top.nextTimeSlot()-ctx.time());
 }
 return 3;
}
