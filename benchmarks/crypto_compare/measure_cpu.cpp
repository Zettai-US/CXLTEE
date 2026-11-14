// Single pinned CPU; AES-256-GCM EVP record timing with persistent keys.
#include <openssl/evp.h>
#include <sched.h>
#include <time.h>
#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <random>
#include <string>
#include <vector>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"check failed %d: %s\n",__LINE__,#x); exit(1); } } while(0)
using Bytes=std::vector<unsigned char>;
Bytes read(const std::string& p) { std::ifstream f(p,std::ios::binary); CHECK(f); return Bytes(std::istreambuf_iterator<char>(f),{}); }
double now(clockid_t c) { timespec t; CHECK(!clock_gettime(c,&t)); return t.tv_sec+t.tv_nsec*1e-9; }
struct Fixture {
    Bytes key,iv,plain,aad,cipher,tag;
    explicit Fixture(std::string p):key(read(p+"/key.bin")),iv(read(p+"/iv.bin")),plain(read(p+"/plain.bin")),aad(read(p+"/aad.bin")),cipher(read(p+"/cipher.bin")),tag(read(p+"/tag.bin")) {}
};
bool operation(EVP_CIPHER_CTX* ctx,bool enc,const Fixture& f,const unsigned char* iv,
               const Bytes& input,Bytes& output,Bytes& tag) {
    int len=0,total=0,fin=0;
    CHECK(EVP_CipherInit_ex(ctx,nullptr,nullptr,nullptr,iv,enc)==1);
    if(!f.aad.empty()) CHECK(EVP_CipherUpdate(ctx,nullptr,&len,f.aad.data(),f.aad.size())==1);
    CHECK(EVP_CipherUpdate(ctx,output.data(),&len,input.data(),input.size())==1);total=len;
    if(!enc) CHECK(EVP_CIPHER_CTX_ctrl(ctx,EVP_CTRL_GCM_SET_TAG,16,tag.data())==1);
    int valid=EVP_CipherFinal_ex(ctx,output.data()+total,&fin);
    if(!valid) return false;
    CHECK(total+fin==int(input.size()));
    if(enc) CHECK(EVP_CIPHER_CTX_ctrl(ctx,EVP_CTRL_GCM_GET_TAG,16,tag.data())==1);
    return true;
}
int main(int argc,char** argv) {
    CHECK(argc==3); int cpu=std::stoi(argv[2]);cpu_set_t set;CPU_ZERO(&set);CPU_SET(cpu,&set);CHECK(!sched_setaffinity(0,sizeof(set),&set));
    std::mt19937 rng(20261114);uint64_t seq=0;
    // Same public fixture key across cases; timed encryption IVs use a disjoint
    // prefix and a globally increasing sequence, including warmups.
    std::array<unsigned char,12> fresh_iv={'T','I','M','E',0,0,0,0,0,0,0,0};
    const int sizes[]={256,1024,4096,16384,65536};
    for(int cohort=0;cohort<3;cohort++) {
        std::vector<int> order;for(int i=0;i<20;i++)order.push_back(i);std::shuffle(order.begin(),order.end(),rng);
        for(int id:order) {
            int n=sizes[id/4],alen=((id/2)%2)*128;bool enc=id%2==0;
            Fixture f(std::string(argv[1])+"/n"+std::to_string(n)+"-a"+std::to_string(alen));
            Bytes out(n+16),verified(n+16),tag=f.tag;
            EVP_CIPHER_CTX *ctx=EVP_CIPHER_CTX_new(),*check=EVP_CIPHER_CTX_new();CHECK(ctx&&check);
            CHECK(EVP_CipherInit_ex(ctx,EVP_aes_256_gcm(),nullptr,f.key.data(),nullptr,enc)==1);
            CHECK(EVP_CipherInit_ex(check,EVP_aes_256_gcm(),nullptr,f.key.data(),nullptr,0)==1);
            CHECK(operation(ctx,enc,f,f.iv.data(),enc?f.plain:f.cipher,out,tag));
            CHECK(std::equal(out.begin(),out.begin()+n,(enc?f.cipher:f.plain).begin()));
            if(enc) CHECK(tag==f.tag);
            // Bad tag and bad ciphertext must fail; no accepted output is used.
            Bytes badtag=f.tag;badtag[0]^=1;
            CHECK(!operation(check,false,f,f.iv.data(),f.cipher,verified,badtag));
            Bytes badct=f.cipher;badct[n/2]^=1;badtag=f.tag;
            CHECK(!operation(check,false,f,f.iv.data(),badct,verified,badtag));
            for(int sample=-2;sample<10;sample++) {
                uint64_t iterations=0;double cs=now(CLOCK_PROCESS_CPUTIME_ID),start=now(CLOCK_MONOTONIC_RAW),end;
                do {
                    for(int batch=0;batch<16;batch++) {
                        if(enc) {++seq;for(int j=0;j<8;j++)fresh_iv[11-j]=seq>>(j*8);}
                        CHECK(operation(ctx,enc,f,enc?fresh_iv.data():f.iv.data(),enc?f.plain:f.cipher,out,tag));
                        __asm__ volatile(""::"r"(out.data()),"r"(tag.data()):"memory");
                        iterations++;
                    }
                    end=now(CLOCK_MONOTONIC_RAW);
                } while(end-start<0.10);
                double cpu_s=now(CLOCK_PROCESS_CPUTIME_ID)-cs;
                if(enc) {
                    Bytes ct(out.begin(),out.begin()+n);
                    CHECK(operation(check,false,f,fresh_iv.data(),ct,verified,tag));
                    CHECK(std::equal(verified.begin(),verified.begin()+n,f.plain.begin()));
                } else CHECK(std::equal(out.begin(),out.begin()+n,f.plain.begin()));
                printf("{\"cohort\":%d,\"sample\":%d,\"bytes\":%d,\"aad_bytes\":%d,\"operation\":\"%s\",\"cpu\":%d,\"iterations\":%llu,\"wall_s\":%.9f,\"cpu_s\":%.9f,\"verified\":true,\"tag_and_cipher_tamper_rejected\":true}\n",cohort,sample,n,alen,enc?"encrypt":"decrypt",cpu,(unsigned long long)iterations,end-start,cpu_s);fflush(stdout);
            }
            EVP_CIPHER_CTX_free(ctx);EVP_CIPHER_CTX_free(check);
        }
    }
}
