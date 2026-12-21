/* CPS: end of the stack. */
#include "wwdiy/net_stack.h"

extern u8 gCpsScavengerThread[];
extern u8 gCpsTcpipThread[];
extern CpsWork gCpsWork;
int CPS_CalmDown(void);
int OS_DestroyThread(void *);
int OS_JoinThread(void *);
void reset_network_vars(int);

/* Ends both threads and forgets the addresses and the receive buffer.
 * The second call waits for the scavenger thread to end. */
void CPS_Cleanup(void) {
    CPS_CalmDown();
    OS_JoinThread(gCpsScavengerThread);
    OS_DestroyThread(gCpsTcpipThread);
    gCpsWork.idleThread = 0;
    reset_network_vars(0);
    gCpsWork.lanBuffer = 0;
    gCpsWork.lanBufferLength = 0;
}
