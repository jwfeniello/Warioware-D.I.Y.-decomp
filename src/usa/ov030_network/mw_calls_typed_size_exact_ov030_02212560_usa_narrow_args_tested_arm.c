/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWC_Netcheck_Create ov030_02212560_usa_narrow_args
#define gNetcheck target_02252768
#define str_ALLOC_DWCnetcheck target_0224f73c
#define str_ALLOC_DWChttp target_0224f750
#define OS_InitMutex target_02093bcc
#define MI_CpuFill8 target_0209561c
#define DWCi_Netcheck_StartThread target_022127f8
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern char str_ALLOC_DWCnetcheck[];
extern char str_ALLOC_DWChttp[];
extern Netcheck gNetcheck;
void OS_InitMutex(u8 *mutex);
void MI_CpuFill8(u32, s32, u32);
void DWCi_Netcheck_StartThread(void);

/* Begins the test whether the internet can be reached (a web page, then the
 * authentication server), in a thread. Returns 0, or 4 without memory. */
s32 DWC_Netcheck_Create(NetcheckParam *param) {
    DwcAlloc alloc;
    void *memory;

    alloc = param->alloc;
    if (gNetcheck.work != 0) {
        return 4;
    }
    memory = alloc(str_ALLOC_DWCnetcheck, sizeof(NetcheckWork));
    gNetcheck.work = memory;
    if (memory == 0) {
        return 4;
    }
    MI_CpuFill8((u32)memory, 0, sizeof(NetcheckWork));
    gNetcheck.work->returnCode = -99999;
    gNetcheck.work->param = *param;
    if (gNetcheck.http != 0) {
        return 4;
    }
    memory = alloc(str_ALLOC_DWChttp, sizeof(HttpWork));
    gNetcheck.http = memory;
    if (memory == 0) {
        return 4;
    }
    gNetcheck.sendSsid = 0;
    OS_InitMutex(gNetcheck.work->mutex);
    DWCi_Netcheck_StartThread();
    return 0;
}
