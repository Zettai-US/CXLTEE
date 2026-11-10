/* Persistent private C-custody state for the NVIDIA RM control adapter. */
#include "cc_session.h"
#include "cc_rm_kdf.h"

static const uint32_t ids[CC_RM_GLOBAL_KEYS] = {
    CC_RM_CPU_GSP_LOCKED_RPC, CC_RM_GSP_CPU_LOCKED_RPC,
    CC_RM_CPU_GSP_DMA, CC_RM_GSP_CPU_DMA, CC_RM_GSP_CPU_REPLAYABLE_FAULT,
    CC_RM_GSP_CPU_NON_REPLAYABLE_FAULT, CC_RM_CPU_GSP_NVLE_P2P_WRAPPING,
    CC_RM_CPU_SEC2_DATA_USER, CC_RM_CPU_SEC2_HMAC_USER,
    CC_RM_CPU_SEC2_DATA_KERNEL, CC_RM_CPU_SEC2_HMAC_KERNEL,
    CC_RM_CPU_SEC2_DATA_SCRUBBER, CC_RM_CPU_SEC2_HMAC_SCRUBBER
};

static void wipe(void *p, size_t n)
{
    volatile uint8_t *b = p;
    while (n--) *b++ = 0;
}
static void copy(void *d, const void *s, size_t n)
{
    uint8_t *dst = d;
    const uint8_t *src = s;
    while (n--) *dst++ = *src++;
}
static int ready(const cc_session_t *s)
{
    return s && s->state == CC_SESSION_ESTABLISHED && s->peer_authenticated &&
           s->custody == CC_CUSTODY_FIRMWARE && s->rm.active &&
           s->firmware_keys_attempted && !s->fabric_kdf_seeded && !s->fabric_kdf_generation;
}
static cc_status_t output(const cc_session_t *s, void *out, size_t n)
{
    if (!out) return CC_ERR_NULL;
    if (s) {
        uintptr_t x = (uintptr_t)s, y = (uintptr_t)out;
        if (x <= y ? y - x < sizeof *s : x - y < n) return CC_ERR_UNSUPPORTED;
    }
    wipe(out, n);
    return !s ? CC_ERR_NULL : ready(s) ? CC_OK : CC_ERR_STATE;
}
static cc_status_t terminal(cc_session_t *s, cc_status_t status)
{
    cc_session_close(s);
    s->state = CC_SESSION_FAILED;
    return status;
}
static int global_index(uint32_t id)
{
    for (unsigned i = 0; i < CC_RM_GLOBAL_KEYS; ++i) if (ids[i] == id) return (int)i;
    return -1;
}
static int channel_index(const cc_session_t *s, uint64_t cookie, uint64_t generation)
{
    if (!cookie || !generation) return -1;
    for (unsigned i = 0; i < CC_RM_MAX_CHANNELS; ++i)
        if (s->rm.channels[i].cookie == cookie && s->rm.channels[i].generation == generation)
            return (int)i;
    return -1;
}

cc_status_t cc_session_rm_start(cc_session_t *s)
{
    if (!s) return CC_ERR_NULL;
    if (s->state != CC_SESSION_ESTABLISHED || !s->peer_authenticated ||
        s->custody != CC_CUSTODY_FIRMWARE || s->firmware_keys_attempted ||
        s->fabric_kdf_seeded || s->fabric_kdf_generation || s->rm.active)
        return CC_ERR_STATE;
    uint8_t master[CC_MASTER_KEY_LEN] = {0};
    s->firmware_keys_attempted = 1;
    wipe(&s->rm, sizeof s->rm);
    cc_status_t st = cc_spdm_export_nvidia_master_key(&s->secrets, master, sizeof master);
    for (unsigned i = 0; st == CC_OK && i < CC_RM_GLOBAL_KEYS; ++i) {
        s->rm.globals[i].id = ids[i];
        st = cc_rm_derive_global_key(master, ids[i], s->rm.globals[i].key);
    }
    if (st == CC_OK) st = cc_keyseed_init(master, &s->rm.ratchet);
    wipe(master, sizeof master);
    if (st != CC_OK) return terminal(s, st);
    s->rm.active = 1;
    return CC_OK;
}

cc_status_t cc_session_rm_global(const cc_session_t *s, uint32_t id, cc_rm_global_material_t *out)
{
    cc_status_t st = output(s, out, sizeof *out);
    if (st != CC_OK) return st;
    int i = global_index(id);
    if (i < 0) return CC_ERR_UNSUPPORTED;
    copy(out, &s->rm.globals[i], sizeof *out);
    return CC_OK;
}

cc_status_t cc_session_rm_update_global(cc_session_t *s, uint32_t id,
                                         uint64_t expected_generation, cc_rm_global_material_t *out)
{
    cc_status_t st = output(s, out, sizeof *out);
    if (st != CC_OK) return st;
    int i = global_index(id);
    if (i < 0) return CC_ERR_UNSUPPORTED;
    cc_rm_global_material_t *old = &s->rm.globals[i];
    if (old->generation != expected_generation) return CC_ERR_STATE;
    if (old->generation == UINT64_MAX) return terminal(s, CC_ERR_STATE);
    st = cc_rm_update_global_key(old->key, id, out->key);
    if (st != CC_OK) return terminal(s, st);
    out->id = id;
    out->generation = old->generation + 1;
    copy(old, out, sizeof *out);
    return CC_OK;
}

unsigned cc_session_rm_channel_capacity(const cc_session_t *s)
{
    unsigned count = 0;
    if (ready(s))
        for (unsigned i = 0; i < CC_RM_MAX_CHANNELS; ++i)
            count += s->rm.channels[i].cookie == 0;
    return count;
}

/* Check capacity and ordering BEFORE a corresponding GSP operation. Once GSP
 * may have consumed a ratchet step, any ambiguous failure requires teardown. */
static cc_status_t next_pair(cc_session_t *s, uint64_t cookie, uint64_t next_generation,
                              cc_rm_channel_material_t *out)
{
    if (s->rm.ratchet.generation == UINT64_MAX) return terminal(s, CC_ERR_STATE);
    if (next_generation != s->rm.ratchet.generation + 1) return CC_ERR_STATE;
    cc_status_t st = cc_keyseed_next(&s->rm.ratchet, out->h2d, out->d2h);
    if (st != CC_OK) return terminal(s, st);
    out->cookie = cookie;
    out->generation = next_generation;
    return CC_OK;
}

cc_status_t cc_session_rm_allocate_channel(cc_session_t *s, uint64_t cookie,
                                            uint64_t next_generation, cc_rm_channel_material_t *out)
{
    cc_status_t st = output(s, out, sizeof *out);
    if (st != CC_OK) return st;
    if (!cookie || cookie <= s->rm.last_cookie) return CC_ERR_STATE;
    unsigned i;
    for (i = 0; i < CC_RM_MAX_CHANNELS; ++i) if (!s->rm.channels[i].cookie) break;
    if (i == CC_RM_MAX_CHANNELS) return CC_ERR_SIZE;
    st = next_pair(s, cookie, next_generation, out);
    if (st != CC_OK) return st;
    copy(&s->rm.channels[i], out, sizeof *out);
    s->rm.last_cookie = cookie;
    return CC_OK;
}

cc_status_t cc_session_rm_channel(const cc_session_t *s, uint64_t cookie,
                                   uint64_t generation, cc_rm_channel_material_t *out)
{
    cc_status_t st = output(s, out, sizeof *out);
    if (st != CC_OK) return st;
    int i = channel_index(s, cookie, generation);
    if (i < 0) return CC_ERR_STATE;
    copy(out, &s->rm.channels[i], sizeof *out);
    return CC_OK;
}

cc_status_t cc_session_rm_rotate_channel(cc_session_t *s, uint64_t cookie,
                                          uint64_t generation, uint64_t next_generation,
                                          cc_rm_channel_material_t *out)
{
    cc_status_t st = output(s, out, sizeof *out);
    if (st != CC_OK) return st;
    int i = channel_index(s, cookie, generation);
    if (i < 0 || s->rm.pinned_cookie == cookie) return CC_ERR_STATE;
    st = next_pair(s, cookie, next_generation, out);
    if (st != CC_OK) return st;
    copy(&s->rm.channels[i], out, sizeof *out);
    return CC_OK;
}

cc_status_t cc_session_rm_pin_channel(cc_session_t *s, uint64_t cookie, uint64_t generation)
{
    if (!s) return CC_ERR_NULL;
    if (!ready(s) || s->rm.pinned_cookie || channel_index(s, cookie, generation) < 0)
        return CC_ERR_STATE;
    s->rm.pinned_cookie = cookie;
    s->rm.pinned_generation = generation;
    return CC_OK;
}

cc_status_t cc_session_rm_unpin_channel(cc_session_t *s, uint64_t cookie, uint64_t generation)
{
    if (!s) return CC_ERR_NULL;
    if (!ready(s) || !cookie || s->rm.pinned_cookie != cookie ||
        s->rm.pinned_generation != generation || channel_index(s, cookie, generation) < 0)
        return CC_ERR_STATE;
    s->rm.pinned_cookie = 0;
    s->rm.pinned_generation = 0;
    return CC_OK;
}

cc_status_t cc_session_rm_retire_channel(cc_session_t *s, uint64_t cookie, uint64_t generation)
{
    if (!s) return CC_ERR_NULL;
    if (!ready(s)) return CC_ERR_STATE;
    int i = channel_index(s, cookie, generation);
    if (i < 0 || s->rm.pinned_cookie == cookie) return CC_ERR_STATE;
    wipe(&s->rm.channels[i], sizeof s->rm.channels[i]);
    return CC_OK;
}
