/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GHTTPProgressCallback ov030_02222870_usa_m2c_consensus_abi_sweep_sp2p4_natural
/* NAMES END */
#include "wwdiy/dwc_core.h"

typedef struct GhttpParam {    /* what DWC keeps for each request */
    void *param;
    u32 unused_04;
    void (*progressCallback)(s32 state, const char *buffer, s32 bufferLength, s32 bytesReceived, void *totalSize, void *param);
} GhttpParam;

/* Passes GameSpy's report on a transfer on to the game. */
void GHTTPProgressCallback(s32 request, s32 state, const char *buffer, s32 bufferLength, s32 bytesReceived, void *totalSize, GhttpParam *param) {
    void (*callback)(s32, const char *, s32, s32, void *, void *);

    callback = param->progressCallback;
    if (callback == NULL) {
        return;
    }
    callback(state, buffer, bufferLength, bytesReceived, totalSize, param->param);
}
