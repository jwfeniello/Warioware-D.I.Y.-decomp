/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MIC_StartAutoSampling main_0209b210_usa_family
#define gMicWork target_021d66ac_a1003
#define MicWaitBusy target_0209b550_a1002
#define MIC_StartAutoSamplingAsync target_0209b0e4_a1000
#define MicGetResultCallback target_0209b540_a1001
/* NAMES END */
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
