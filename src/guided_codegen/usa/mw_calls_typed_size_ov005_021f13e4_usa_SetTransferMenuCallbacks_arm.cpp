/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetTransferMenuCallbacks_021f13e4 ov005_021f13e4_usa_SetTransferMenuCallbacks
#define QueueTransferPromptCallbacks target_022007c8
#define gNoCallback target_020bfc00
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
extern "C" {
extern MemberCallbackRecord target_02204fa0[], gNoCallback, target_02205a90,
    target_022057a0;
void QueueTransferPromptCallbacks(void *, MemberCallbackRecord, MemberCallbackRecord, int);
}

extern "C" void SetTransferMenuCallbacks_021f13e4(void *s) {
  QueueTransferPromptCallbacks(s, target_022057a0, target_02204fa0[255], 2);
}
