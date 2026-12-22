/* CPS: end of the stack. */
#include "wwdiy/net_stack.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_lib_network.h"
#include "wwdiy/decls/main_lib_nitro.h"

extern CpsWork gCpsWork;
int OS_DestroyThread(void *);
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
