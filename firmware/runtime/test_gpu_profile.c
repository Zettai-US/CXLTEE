#include "gpu_profile.h"

#include <stdint.h>
#include <stdio.h>
#include <string.h>

static unsigned tests;
static unsigned failures;
static void expect(int condition, const char *name)
{
    ++tests;
    if (condition) printf("PASS: %s\n", name);
    else { ++failures; fprintf(stderr, "FAIL: %s\n", name); }
}

int main(void)
{
    uint8_t root[] = { 0x30, 0x00 };
    gv_golden_t golden;
    cxltee_gpu_profile_t profile;

    memset(&golden, 0, sizeof golden);
    golden.index = 1u;
    golden.active = 1u;
    golden.size = 48u;
    golden.n_alts = 1u;
    golden.alt[0][0] = 1u;
    profile = (cxltee_gpu_profile_t){
        root, sizeof root, &golden, 1u, 739768u, 0u, NULL, NULL, 0u, NULL, NULL, 0u
    };
    expect(cxltee_gpu_profile_validate(&profile),
           "complete provisioned GPU policy validates");
    profile.boot_cert_count = 2;
    expect(!cxltee_gpu_profile_validate(&profile), "missing boot pin certificates rejected");
    const uint8_t *pins[] = {root, root};
    size_t pin_lengths[] = {sizeof root, sizeof root};
    profile.boot_certs = pins; profile.boot_cert_lens = pin_lengths;
    expect(cxltee_gpu_profile_validate(&profile), "bounded boot certificate storage accepted");
    pin_lengths[1] = 0;
    expect(!cxltee_gpu_profile_validate(&profile), "empty boot pin certificate rejected");
    pin_lengths[1] = sizeof root;
    profile.boot_cert_count = 3;
    expect(!cxltee_gpu_profile_validate(&profile), "excess boot pin certificates rejected");
    profile.boot_cert_count = 2;
    profile.goldens = NULL;
    expect(!cxltee_gpu_profile_validate(&profile),
           "missing RIM policy fails closed");
    profile.goldens = &golden;
    profile.validation_days = 0u;
    expect(!cxltee_gpu_profile_validate(&profile),
           "missing certificate validation date fails closed");
    profile.validation_days = 739768u;
    golden.active = 0u;
    expect(!cxltee_gpu_profile_validate(&profile),
           "inactive placeholder golden is rejected");
    golden.active = 1u;
    golden.n_alts = 0u;
    expect(!cxltee_gpu_profile_validate(&profile),
           "golden without alternatives is rejected");

    if (failures != 0u) return 1;
    printf("ALL cxltee_gpu_profile TESTS PASSED (%u checks)\n", tests);
    return 0;
}
