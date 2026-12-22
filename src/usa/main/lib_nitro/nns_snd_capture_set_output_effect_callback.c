#include "wwdiy/nitro_libs.h"
#include "wwdiy/decls/main_lib_nitro.h"

typedef struct SndOutputEffect {
    u32 type;                      /* 0x00 */
    void *process;                 /* 0x04 the function for the type */
    void (*callback)();            /* 0x08 */
    void *callbackArg;             /* 0x0C */
} SndOutputEffect;
extern SndOutputEffect gSndOutputEffect;


/* Sets the function that gets the captured sound before the output effect is
 * applied to it. */
void NNS_SndCaptureSetOutputEffectCallback(void (*callback)(), void *arg) {
    u32 state = OS_DisableInterrupts();

    gSndOutputEffect.callback = callback;
    gSndOutputEffect.callbackArg = arg;
    OS_RestoreInterrupts(state);
}
