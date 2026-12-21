/* SSL: priority of the slow arithmetic. */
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
