#include "td_gpu_bootstrap.h"
#include <string.h>
static int overlaps(const void *a, size_t n, const void *b, size_t m)
{
    uintptr_t x = (uintptr_t)a, y = (uintptr_t)b;
    return x <= y ? y - x < n : x - y < m;
}
static cc_status_t bootstrap_run(td_gpu_peer_t *peer, td_rm_client_t *rm,
                                 const td_gpu_bootstrap_io_t *io, uint8_t *rx, uint8_t *tx,int boot)
{
    if (!peer || !rm || !io || !rx || !tx)
        return CC_ERR_NULL;
    const void *p[] = {peer, rm, io, rx, tx};
    const size_t n[] = {sizeof(*peer), sizeof(*rm), sizeof(*io), TD_GPU_RECORD_CAPACITY,
                        TD_GPU_RECORD_CAPACITY};
    for (unsigned i = 0; i < 5; i++)
        for (unsigned j = i + 1; j < 5; j++)
            if (overlaps(p[i], n[i], p[j], n[j]))
                return CC_ERR_UNSUPPORTED;
    if (!io->receive || !io->send || !io->rm_exchange || !io->max_records ||
        peer->phase != TD_GPU_READY)
        return CC_ERR_STATE;
    const uint8_t *b = (const uint8_t *)rm;
    uint8_t any = 0;
    for (size_t i = 0; i < sizeof(*rm); i++)
        any |= b[i];
    if (any)
        return CC_ERR_STATE;
    cc_status_t status = CC_ERR_STATE;
    cc_session_t *session = peer->session;
    for (uint32_t record = 0; record < io->max_records; record++) {
        size_t received = TD_GPU_RECORD_CAPACITY, sent = TD_GPU_RECORD_CAPACITY;
        status = io->receive(io->ctx, rx, &received);
        if (status == CC_OK && received > TD_GPU_RECORD_CAPACITY)
            status = CC_ERR_SIZE;
        if (status == CC_OK)
            status = td_gpu_peer_handle(peer, rx, received, tx, &sent);
        memset(rx, 0, TD_GPU_RECORD_CAPACITY);
        if (status == CC_OK)
            status = io->send(io->ctx, tx, sent);
        memset(tx, 0, TD_GPU_RECORD_CAPACITY);
        if (status != CC_OK)
            break;
        if (peer->phase == TD_GPU_HANDED_OFF) {
            if (peer->boot_handoff != (boot != 0)) {
                status = CC_ERR_AUTH;
                break;
            }
            status = td_gpu_peer_release(peer);
            if (status == CC_OK)
                status = td_rm_client_init(rm, session, io->rm_exchange, io->ctx);
            if (status == CC_OK)
                return CC_OK;
            cc_session_close(session);
            return status;
        }
    }
    td_gpu_peer_close(peer);
    return status == CC_OK ? CC_ERR_STATE : status;
}
cc_status_t td_gpu_bootstrap_run(td_gpu_peer_t *p,td_rm_client_t *r,
    const td_gpu_bootstrap_io_t *io,uint8_t *rx,uint8_t *tx)
{return bootstrap_run(p,r,io,rx,tx,0);}
cc_status_t td_gpu_bootstrap_run_boot(td_gpu_peer_t *p,td_rm_client_t *r,
    const td_gpu_bootstrap_io_t *io,uint8_t *rx,uint8_t *tx)
{return bootstrap_run(p,r,io,rx,tx,1);}
