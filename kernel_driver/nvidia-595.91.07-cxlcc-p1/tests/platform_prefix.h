/* CONF_COMPUTE_CAPS is extracted verbatim from the pinned NVIDIA header.
 * Only the manager boundary is synthetic; no platform decision is mocked.
 * Deliberately no GPU traversal or RM-lock functions are provided here.
 */
typedef struct {
    NvU32 gpuAttachCount;
    CONF_COMPUTE_CAPS ccCaps;
} OBJGPUMGR;
static OBJGPUMGR test_manager = {
    .gpuAttachCount = 1,
    .ccCaps = {.bHccFeatureCapable = NV_TRUE, .bCCFeatureEnabled = NV_TRUE}
};
#define SYS_GET_INSTANCE() 0
#define SYS_GET_GPUMGR(system) (&test_manager)
/* Existing negative suites now disable actual input CC state, not the helper. */
#define test_platform_allowed test_manager.ccCaps.bCCFeatureEnabled
