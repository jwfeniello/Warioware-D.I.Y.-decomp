/* SSL: priority of the slow arithmetic. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define exit_computebound main_0207febc_usa_context
#define OS_SetThreadPriority target_02093600
#define OSi_ThreadInfo target_021d4680
/* NAMES END */
#include "wwdiy/net_stack.h"

int OS_SetThreadPriority();
extern NetThreadInfo OSi_ThreadInfo;

/* Gives the running thread its old priority back. */
void exit_computebound(u32 oldPriority) {
    if (oldPriority >= OS_PRIORITY_COUNT) {
        return;
    }
    OS_SetThreadPriority(OSi_ThreadInfo.current, oldPriority);
}
