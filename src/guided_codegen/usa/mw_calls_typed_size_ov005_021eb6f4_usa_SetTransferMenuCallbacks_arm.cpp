#include "src/guided_codegen/usa/member_callback.h"
extern "C" {
extern MemberCallbackRecord target_02204fa0[], target_020bfc00, target_02205a90,
    target_022057a0;
void target_022007c8(void *, MemberCallbackRecord, MemberCallbackRecord, int);
}

extern "C" void ov005_021eb6f4_usa_SetTransferMenuCallbacks(void *s) {
  target_022007c8(s, target_020bfc00, target_02204fa0[356], 1);
}
