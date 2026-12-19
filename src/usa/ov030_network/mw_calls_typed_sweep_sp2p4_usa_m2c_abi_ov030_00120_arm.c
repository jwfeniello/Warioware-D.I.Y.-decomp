/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWC_Netcheck_Abort ov030_02212738_usa_m2c_abi_sweep_sp2p4_natural
#define gNetcheck target_02252768
#define OS_JoinThread target_020933e0
#define DWC_Auth_Abort target_0220ff60
#define DWC_Http_Abort target_02211430
/* NAMES END */
#include "wwdiy/dwc_core.h"

void OS_JoinThread();
void DWC_Auth_Abort();
extern s32 DWC_Http_Abort();
extern Netcheck gNetcheck;

/* Stops the connection test and waits for its thread; its code is then -7. */
void DWC_Netcheck_Abort(void) {
    if (gNetcheck.work == NULL) {
        return;
    }
    if (gNetcheck.http != 0) {
        DWC_Http_Abort();
    }
    DWC_Auth_Abort();
    if (THREAD_ID(gNetcheck.work->thread) != 0) {
        OS_JoinThread(gNetcheck.work->thread);
    }
    gNetcheck.work->returnCode = -7;
}
