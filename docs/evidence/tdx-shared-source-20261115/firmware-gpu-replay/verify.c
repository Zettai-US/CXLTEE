#include <stdio.h>
#include <string.h>
#include "gv_verify.h"
#include "gv_report.h"
#include "gpu_profile.h"
#include "evidence.h"
int main(void) {
 cxltee_gpu_profile_t profile;gv_trust_anchor_t ta;gv_claims_t claims;
 if(!cxltee_gpu_profile_load(&profile))return 2;
 if(gv_x509_build_ta(profile.root_der,profile.root_der_len,&ta)!=GV_OK)return 3;
 gv_golden_set_t goldens={profile.goldens,profile.golden_count};
 gv_evidence_t ev={report,sizeof(report),certs,cert_lengths,sizeof(certs)/sizeof(certs[0])};
 gv_policy_t p={&GV_SETTINGS_BLACKWELL,&ta,&goldens,nonce,CHECK_DAYS,CHECK_SECONDS};
 const char *stage=NULL;gv_status_t v=gv_verify(&ev,&p,&claims,&stage);
 if(v!=GV_OK){printf("{\"result\":\"REJECTED\",\"stage\":\"%s\"}\n",stage);return 1;}
 printf("{\"scope\":\"offline firmware C verification of captured real GPU evidence\",\"result\":\"GPU_POLICY_REPLAY_PASS\",\"policy_goldens\":%zu,\"driver\":\"%.*s\",",profile.golden_count,claims.driver_version_len,claims.driver_version);
 gv_report_t r;if(gv_report_parse(report,sizeof(report),&GV_SETTINGS_BLACKWELL,&r)!=GV_OK)return 4;
 printf("\"report_blocks\":%u,\"indices_not_selected_by_policy\":[",r.num_blocks);int count=0;
 for(unsigned i=0;i<r.num_blocks;i++) {
  int covered=0;for(size_t j=0;j<profile.golden_count;j++)if(profile.goldens[j].active && profile.goldens[j].index==r.blocks[i].index-1)covered=1;
  if(!covered){printf("%s%u",count?",":"",r.blocks[i].index-1);count++;}
 }
 unsigned char wrong_nonce[sizeof(nonce)];memcpy(wrong_nonce,nonce,sizeof(nonce));wrong_nonce[0]^=1;p.nonce=wrong_nonce;
 v=gv_verify(&ev,&p,&claims,&stage);int nonce_ok=v==GV_ERR_NONCE_MISMATCH && stage && !strcmp(stage,"nonce");p.nonce=nonce;
 unsigned char corrupt[sizeof(report)];memcpy(corrupt,report,sizeof(report));corrupt[100]^=1;ev.report=corrupt;
 v=gv_verify(&ev,&p,&claims,&stage);int sig_ok=v==GV_ERR_SIG_VERIFY && stage && !strcmp(stage,"signature");ev.report=report;
 gv_golden_t altered[CXLTEE_GPU_PROFILE_MAX_GOLDENS];memcpy(altered,profile.goldens,profile.golden_count*sizeof(*altered));altered[0].alt[0][0]^=1;goldens.g=altered;
 v=gv_verify(&ev,&p,&claims,&stage);int rim_ok=v==GV_ERR_MEAS_MISMATCH && stage && !strcmp(stage,"rim");
 printf("],\"wrong_nonce_rejected\":%s,\"corrupt_report_rejected\":%s,\"wrong_golden_rejected\":%s,\"physical_fpga_execution\":false}\n",nonce_ok?"true":"false",sig_ok?"true":"false",rim_ok?"true":"false");
 return (nonce_ok && sig_ok && rim_ok)?0:5;
}
