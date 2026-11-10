#include "producer_key.h"

#include "sb_cc_platform.h"

#include <stdio.h>
#include <string.h>

static uint8_t installed[32];
static unsigned installed_slot;

static cc_status_t install(void *ctx, unsigned slot,
                           const uint8_t *key, size_t length)
{
    (void)ctx;
    if (length != sizeof installed)
        return CC_ERR_SIZE;
    memcpy(installed, key, length);
    installed_slot = slot;
    return CC_OK;
}

static unsigned tests, failures;
static void expect(int condition, const char *name)
{
    ++tests;
    if (condition) printf("PASS: %s\n", name);
    else { ++failures; fprintf(stderr, "FAIL: %s\n", name); }
}

int main(void)
{
    static const uint8_t expected[32] = {
        0x4f,0x5a,0xdc,0xa1,0x7b,0xc4,0x3c,0x44,
        0x54,0xa5,0xeb,0x53,0x58,0xa6,0x93,0xa4,
        0x2c,0xd5,0x5a,0xcb,0x1f,0x98,0x3b,0xd0,
        0x30,0x78,0xf0,0xb8,0xb4,0xd6,0x67,0x53
    };
    cc_responder_t responder;
    cc_platform_t platform;

    memset(&responder, 0, sizeof responder);
    memset(&platform, 0, sizeof platform);
    responder.state = CC_RSP_ESTABLISHED;
    responder.hash = CC_HASH_SHA256;
    responder.session_id = UINT32_C(0x11223344);
    responder.secrets.hash = CC_HASH_SHA256;
    for (unsigned i = 0u; i < 32u; ++i)
        responder.secrets.export_master_secret[i] = (uint8_t)i;
    platform.key_install = install;

    expect(cxltee_install_producer_key(
               &responder, &platform, SB_CC_SLOT_PRODUCER_ACTIVE) == CC_OK &&
           installed_slot == SB_CC_SLOT_PRODUCER_ACTIVE &&
           memcmp(installed, expected, sizeof expected) == 0,
           "TD SPDM export master derives the independent producer key KAT");

    uint8_t transient[32];
    memset(transient, 0xa5, sizeof transient);
    expect(cxltee_derive_producer_key(&responder, transient) == CC_OK &&
           memcmp(transient, expected, sizeof transient) == 0,
           "reservation rederives exactly the installed producer K1");

    responder.state = CC_RSP_NEGOTIATED;
    memset(installed, 0, sizeof installed);
    memset(transient, 0xa5, sizeof transient);
    expect(cxltee_derive_producer_key(&responder, transient) == CC_ERR_STATE &&
           memcmp(transient, (uint8_t[32]){0}, sizeof transient) == 0,
           "K1 rederivation rejects an unestablished responder and erases output");
    expect(cxltee_install_producer_key(
               &responder, &platform, SB_CC_SLOT_PRODUCER_ACTIVE) ==
               CC_ERR_STATE && installed[0] == 0u,
           "producer key cannot install before the DSM session is established");

    responder.state = CC_RSP_ESTABLISHED;
    platform.key_install = NULL;
    expect(cxltee_install_producer_key(
               &responder, &platform, SB_CC_SLOT_PRODUCER_ACTIVE) ==
               CC_ERR_NULL,
           "missing write-only producer slot fails closed");

    if (failures != 0u) return 1;
    printf("ALL cxltee_producer_key TESTS PASSED (%u checks)\n", tests);
    return 0;
}
