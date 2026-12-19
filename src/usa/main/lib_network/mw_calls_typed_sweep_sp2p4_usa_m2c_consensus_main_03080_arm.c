/* CPS: end of the stack. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CPS_Cleanup main_0207b308_usa_m2c_consensus_sweep_sp2p4_natural
#define gCpsWork target_021cdb44
#define gCpsScavengerThread target_021cdcec
#define gCpsTcpipThread target_021cddac
#define CPS_CalmDown target_0207b2a8
#define OS_DestroyThread target_0209334c
#define OS_JoinThread target_020933e0
#define reset_network_vars target_0207af34
/* NAMES END */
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
