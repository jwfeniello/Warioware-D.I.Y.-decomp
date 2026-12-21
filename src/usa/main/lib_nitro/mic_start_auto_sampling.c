#include "wwdiy/nitro_libs.h"

typedef struct MicWork {
    u8 unused00[0x10];
    s32 result;                    /* 0x10 of the request that was waited for */
} MicWork;
extern MicWork gMicWork;

extern void MicWaitBusy(void);
extern s32 MIC_StartAutoSamplingAsync(void *parameters, void (*callback)(), void *arg);
extern void MicGetResultCallback();

/* Starts the continuous recording into a ring buffer. Waits for the ARM7's
 * answer and returns it, 0 for success. */
s32 MIC_StartAutoSampling(void *parameters) {
    gMicWork.result = MIC_StartAutoSamplingAsync(parameters, MicGetResultCallback, NULL);
    if (gMicWork.result == 0) {
        MicWaitBusy();
    }
    return gMicWork.result;
}
