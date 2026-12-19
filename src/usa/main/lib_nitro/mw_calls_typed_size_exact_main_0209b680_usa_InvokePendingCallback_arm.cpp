/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PMi_CallCallbackAndUnlock main_0209b680_usa_InvokePendingCallback
#define PMi_Work target_021d66cc
/* NAMES END */
#include "wwdiy/nitro_libs.h"

extern "C" PMWork PMi_Work;

/* Ends a request: frees the line for the next one, then runs the callback. */
extern "C" void PMi_CallCallbackAndUnlock(int result) {
    void (*callback)(u32, void *) = PMi_Work.callback;
    void *arg = PMi_Work.arg;

    PMi_Work.lock = FALSE;
    if (callback == NULL) {
        return;
    }
    PMi_Work.callback = NULL;
    callback(result, arg);
}
