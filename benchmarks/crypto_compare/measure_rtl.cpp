// Real project AES-GCM RTL, driven through public ready/valid ports only.
#include "Vaes_gcm_256.h"
#include "verilated.h"
#include <array>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <string>
#include <vector>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"check failed %d: %s cycle=%llu\n",__LINE__,#x,(unsigned long long)cycles); exit(1); } } while(0)
uint64_t cycles=0;
using Bytes=std::vector<unsigned char>;
Bytes read(const std::string& p) { std::ifstream f(p,std::ios::binary);CHECK(f);return Bytes(std::istreambuf_iterator<char>(f),{}); }
struct Fixture {
    Bytes key,iv,plain,aad,cipher,tag;
    explicit Fixture(std::string p):key(read(p+"/key.bin")),iv(read(p+"/iv.bin")),plain(read(p+"/plain.bin")),aad(read(p+"/aad.bin")),cipher(read(p+"/cipher.bin")),tag(read(p+"/tag.bin")) {}
};
template<class W> void pack(W& dest,const unsigned char* src,int n) {
    for(int i=0;i<n/4;i++)dest[i]=0;
    for(int i=0;i<n;i++)dest[(n-1-i)/4]|=uint32_t(src[i])<<(8*((n-1-i)%4));
}
template<class W> Bytes unpack(const W& words,int n) {
    Bytes out(n);for(int i=0;i<n;i++)out[i]=words[(n-1-i)/4]>>(8*((n-1-i)%4));return out;
}
void tick(Vaes_gcm_256& d) { d.clk=0;d.eval();d.clk=1;d.eval();cycles++;d.clk=0;d.eval(); }
void wait_ready(Vaes_gcm_256& d) { for(int i=0;!d.ready&&i<2000;i++)tick(d);CHECK(d.ready); }
void run(Vaes_gcm_256& d,const Fixture& f,bool enc,int mutation,int repeat) {
    wait_ready(d);d.encrypt=enc;pack(d.iv,f.iv.data(),12);
    Bytes tag=f.tag,input=enc?f.plain:f.cipher;
    if(mutation==1)tag[0]^=1;
    if(mutation==2)input[input.size()/2]^=1;
    pack(d.tag_in,tag.data(),16);
    d.start=1;d.aad_valid=!f.aad.empty();d.data_valid=0;
    if(!f.aad.empty())pack(d.aad,f.aad.data(),16);
    tick(d);const uint64_t accepted=cycles;d.start=0;
    size_t ai=0,di=0;Bytes captured;Bytes got_tag;
    uint64_t first_data=0,tag_cycle=0;bool complete=false;
    for(int timeout=0;timeout<1000000;timeout++) {
        d.aad_valid=ai<f.aad.size();d.aad_last=ai+16==f.aad.size();
        if(d.aad_valid)pack(d.aad,f.aad.data()+ai,16);
        d.data_valid=di<input.size()&&ai==f.aad.size();d.data_last=di+64==input.size();d.data_blocks=4;
        if(d.data_valid)for(int lane=0;lane<4;lane++) {
            std::array<uint32_t,4> w={};pack(w,input.data()+di+lane*16,16);
            for(int j=0;j<4;j++)d.data_in[lane*4+j]=w[j];
        }
        d.eval();bool ah=d.aad_valid&&d.aad_ready,dh=d.data_valid&&d.data_ready;
        tick(d);if(ah)ai+=16;if(dh)di+=64;
        if(d.data_out_valid) {
            if(!first_data)first_data=cycles;
            for(int lane=0;lane<4;lane++) {
                std::array<uint32_t,4> w;for(int j=0;j<4;j++)w[j]=d.data_out[lane*4+j];
                Bytes b=unpack(w,16);captured.insert(captured.end(),b.begin(),b.end());
            }
        }
        if(d.tag_valid) { CHECK(got_tag.empty());got_tag=unpack(d.tag_out,16);tag_cycle=cycles; }
        if(d.done) { complete=true;break; }
    }
    CHECK(complete);CHECK(ai==f.aad.size());CHECK(di==input.size());CHECK(captured.size()==input.size());
    CHECK(d.auth_valid==!enc);if(!enc)CHECK(bool(d.auth_fail)==bool(mutation));
    if(mutation!=2) { CHECK(captured==(enc?f.cipher:f.plain));CHECK(got_tag==f.tag); }
    CHECK(first_data&&tag_cycle&&first_data<=tag_cycle&&tag_cycle<=cycles);
    printf("{\"bytes\":%zu,\"aad_bytes\":%zu,\"operation\":\"%s\",\"repeat\":%d,\"mutation\":%d,\"first_output_cycles\":%llu,\"tag_cycles\":%llu,\"done_cycles\":%llu,\"verified\":true,\"authentication_rejected\":%s}\n",input.size(),f.aad.size(),enc?"encrypt":"decrypt",repeat,mutation,(unsigned long long)(first_data-accepted),(unsigned long long)(tag_cycle-accepted),(unsigned long long)(cycles-accepted),mutation?"true":"false");
    d.aad_valid=0;d.data_valid=0;tick(d);
}
int main(int argc,char** argv) {
    CHECK(argc==2);Verilated::commandArgs(argc,argv);Vaes_gcm_256 d;
    d.rst_n=0;d.zeroize=0;d.start=0;d.key_valid=0;d.aad_valid=0;d.data_valid=0;
    for(int i=0;i<5;i++)tick(d);d.rst_n=1;tick(d);
    Fixture first(std::string(argv[1])+"/n256-a0");pack(d.key,first.key.data(),32);
    d.key_valid=1;tick(d);d.key_valid=0;wait_ready(d);
    for(int n:{256,1024,4096,16384,65536})for(int a:{0,128}) {
        Fixture f(std::string(argv[1])+"/n"+std::to_string(n)+"-a"+std::to_string(a));
        for(int repeat=0;repeat<3;repeat++) {run(d,f,true,0,repeat);run(d,f,false,0,repeat);}
        run(d,f,false,1,-1);run(d,f,false,2,-1);
    }
    d.final();
}
