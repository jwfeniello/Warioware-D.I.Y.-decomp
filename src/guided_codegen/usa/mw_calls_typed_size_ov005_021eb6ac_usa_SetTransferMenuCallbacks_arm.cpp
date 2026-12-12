/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetTransferMenuCallbacks_021eb6ac ov005_021eb6ac_usa_SetTransferMenuCallbacks
#define gNoCallback target_020bfc00
#define QueueTransferPromptCallbacks target_022007c8
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
extern "C" {
extern MemberCallbackRecord target_02204fa0[], gNoCallback, target_02205a90,
    target_022057a0;
void QueueTransferPromptCallbacks(void *, MemberCallbackRecord, MemberCallbackRecord, int);
}

extern "C" void SetTransferMenuCallbacks_021eb6ac(void *s) {
  QueueTransferPromptCallbacks(s, gNoCallback, target_02204fa0[357], 1);
}
