/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NNS_SndCaptureSetOutputEffectCallback main_0208f148_usa_context
#define gSndOutputEffect target_020c7bd0
#define OS_DisableInterrupts target_02094b6c
#define OS_RestoreInterrupts target_02094b80
/* NAMES END */
#include "wwdiy/nitro_libs.h"

typedef struct SndOutputEffect {
    u32 type;                      /* 0x00 */
    void *process;                 /* 0x04 the function for the type */
    void (*callback)();            /* 0x08 */
    void *callbackArg;             /* 0x0C */
} SndOutputEffect;
extern SndOutputEffect gSndOutputEffect;

extern u32 OS_DisableInterrupts(void);
extern u32 OS_RestoreInterrupts(u32 state);

/* Sets the function that gets the captured sound before the output effect is
 * applied to it. */
void NNS_SndCaptureSetOutputEffectCallback(void (*callback)(), void *arg) {
    u32 state = OS_DisableInterrupts();

    gSndOutputEffect.callback = callback;
    gSndOutputEffect.callbackArg = arg;
    OS_RestoreInterrupts(state);
}
