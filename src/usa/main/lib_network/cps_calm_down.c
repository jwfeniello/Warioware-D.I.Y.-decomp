/* CPS: asking the stack to stop. */
#include "wwdiy/net_stack.h"

int OS_WakeupThreadDirect();
int OS_RestoreInterrupts();
extern u8 gCpsScavengerThread[];
extern CpsWork gCpsWork;
int OS_IsThreadTerminated();
int OS_DisableInterrupts();

/* Asks the scavenger thread to end (once) and returns 1 when it has. */
int CPS_CalmDown(void) {
    int irq;
    int hasEnded;

    irq = OS_DisableInterrupts();
    hasEnded = OS_IsThreadTerminated(gCpsScavengerThread);
    if ((hasEnded == 0) && (gCpsWork.stopRequested == 0)) {
        gCpsWork.stopRequested = 1;
        OS_WakeupThreadDirect(gCpsScavengerThread);
    }
    OS_RestoreInterrupts(irq);
    return hasEnded;
}
