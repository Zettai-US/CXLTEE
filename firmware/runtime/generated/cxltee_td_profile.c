#include "td_profile.h"
/* Unprovisioned: generate an immutable deployment configuration, then sign the
 * runtime. Zero configuration cannot start the clock or admit a TD. */
const cxltee_td_deployment_t cxltee_td_deployment = {0};
