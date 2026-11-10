/* Test adapter to Intel QVL v1.27's own parser/crypto. This checks only signature
 * links, NOT certificates/TCB/time/TD identity or admission. Host test only. */
#include <QuoteVerification/Quote.h>
#include <OpensslHelpers/KeyUtils.h>
#include <OpensslHelpers/DigestUtils.h>
#include <OpensslHelpers/SignatureVerification.h>
#include <algorithm>
#include <cstdint>
#include <vector>

extern "C" int td_qvl_signature_links(const uint8_t *wire, size_t length,
                                      const uint8_t *point)
{
    using namespace intel::sgx::dcap;
    try {
        Quote q;
        if (!wire || !point || point[0] != 4) return 6;
        if (!q.parse(std::vector<uint8_t>(wire, wire + length)) || !q.validate())
            return 3;
        auto pck = crypto::rawToP256PubKey(std::vector<uint8_t>(point, point + 65));
        if (!pck || !crypto::verifySha256EcdsaSignature(q.getQeReportSignature(),
                                                       q.getQeReport().rawBlob(), *pck))
            return 6;
        std::vector<uint8_t> bound(q.getAttestKeyData().begin(), q.getAttestKeyData().end());
        bound.insert(bound.end(), q.getQeAuthData().begin(), q.getQeAuthData().end());
        const auto digest = crypto::sha256Digest(bound);
        if (!std::equal(digest.begin(), digest.end(), q.getQeReport().reportData.begin()))
            return 7;
        auto att = crypto::rawToP256PubKey(q.getAttestKeyData());
        if (!att || !crypto::verifySha256EcdsaSignature(q.getQuoteSignature(),
                                                       q.getSignedData(), *att))
            return 6;
        return 0;
    } catch (...) {
        return 3;
    }
}
