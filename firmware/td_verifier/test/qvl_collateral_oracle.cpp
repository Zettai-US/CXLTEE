/* HOST TEST ONLY: call Intel QVL's own parser, QE report verifier and TCB
 * evaluators. This deliberately excludes signatures, certificate/claim binding,
 * module MRSIGNER/attributes, time and admission. It compares the intersection
 * of our strict UpToDate-only policy with supported QVL TCB/QE decisions. */
#include <QuoteVerification/Quote.h>
#include <Verifiers/EnclaveReportVerifier.h>
#include <Verifiers/Checks/EvaluateTcb.h>
#include <OpensslHelpers/KeyUtils.h>
#include <OpensslHelpers/SignatureVerification.h>
#include <cstdint>
#include <string>
#include <vector>

extern "C" int td_qvl_tcb_qe(const char *tcb_json, const char *qe_json,
    const uint8_t *sgx, uint32_t pce, const uint8_t *wire, size_t len)
{
    using namespace intel::sgx::dcap;
    try {
        auto tcb = parser::json::TcbInfo::parse(tcb_json);
        auto qe = parser::json::EnclaveIdentity::parse(qe_json);
        Quote quote;
        if (!quote.parse(std::vector<uint8_t>(wire,wire+len)) || !quote.validate()) return 1;
        if (EnclaveReportVerifier{}.verify(&qe, quote.getQeReport()) != STATUS_OK) return 2;
        const std::vector<uint8_t> components(sgx,sgx+16);
        const auto evaluate = [&](const std::array<uint8_t,16>& svn) {
            Status status = STATUS_TCB_NOT_SUPPORTED;
            std::time_t date = 0;
            std::vector<std::string> advisory;
            return tdxEvaluateTCB(components,pce,quote.getQeReport().isvSvn,
                    std::vector<uint8_t>(svn.begin(),svn.end()),tcb,&qe,status,date,advisory) == STATUS_OK && status == STATUS_OK;
        };
        if (!evaluate(quote.getTeeTcbSvn())) return 3;
        if (quote.getBody().bodyType >= 3 && !evaluate(quote.getTeeTcbSvn2())) return 4;
        return 0;
    } catch (...) { return 5; }
}

/* Test signer points only. This is QVL's own canonical body plus crypto, with
 * no certificate chain authentication; used to catch serializer differences. */
extern "C" int td_qvl_collateral_signature(const char *json, int qe, const uint8_t *point)
{
    using namespace intel::sgx::dcap;
    try {
        auto key = crypto::rawToP256PubKey(std::vector<uint8_t>(point, point+65));
        if (!key) return 1;
        if (qe) {
            auto body = parser::json::EnclaveIdentity::parse(json);
            return crypto::verifySha256EcdsaSignature(body.getSignature(), body.getBody(), *key) ? 0 : 2;
        }
        auto body = parser::json::TcbInfo::parse(json);
        return crypto::verifySha256EcdsaSignature(body.getSignature(), body.getInfoBody(), *key) ? 0 : 2;
    } catch (...) { return 3; }
}
