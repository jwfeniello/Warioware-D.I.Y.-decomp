/* CPS: asking the stack to stop. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CPS_CalmDown main_0207b2a8_usa_refined
#define gCpsScavengerThread target_021cdcec
#define gCpsWork target_021cdb44
#define OS_WakeupThreadDirect target_020934dc
#define OS_RestoreInterrupts target_02094b80
#define OS_IsThreadTerminated target_02093410
#define OS_DisableInterrupts target_02094b6c
/* NAMES END */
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
