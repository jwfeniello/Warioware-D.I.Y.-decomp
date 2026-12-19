/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define main_initGame ov030_0222da90_usa_InitGame
#define GX_DispOff target_0208fd44
#define OS_IsAlarmAvailable target_020947d0
#define OS_Terminate target_02094ec0
#define FX_Init target_0208fbc0
#define OS_IsTickAvailable target_020945dc
#define GX_VBlankIntr target_0208fd10
#define FS_Init target_02098a70
#define TP_Init target_0209a95c
#define RTC_Init target_0209c4ac
#define DWCi_ClearVram target_02244710
#define DWCi_HEAPlInit target_02243804
#define DWCi_ITRlIntr target_022440e8
#define DWCi_TSKlInit target_02244974
#define DWCi_ARClInit target_02241c8c
#define DWCi_IPTlInit target_02243958
#define DWCi_EFFlInit target_02242960
#define DWC_BM_Init target_02214f28
#define gDwcUtilMain target_022556cc
#define DWCi_HEAPlAllocEx target_022438b4
#define DWCi_HEAPlFree_ target_022438d8
/* NAMES END */
#include "wwdiy/dwc_util.h"

extern "C" {
void GX_DispOff();
int OS_IsTickAvailable();
int OS_IsAlarmAvailable();                           /* probably OS_IsAlarmAvailable */
void OS_Terminate();
void GX_VBlankIntr(int enabled);
void FX_Init();                             /* probably FX_Init */
void FS_Init(int dma);
void TP_Init();
void RTC_Init();
void DWCi_ClearVram();
void DWCi_HEAPlInit(void *memory);
void DWCi_ITRlIntr();
void DWCi_TSKlInit();
void DWCi_ARClInit();
void DWCi_IPTlInit();
void DWCi_EFFlInit();
void DWC_BM_Init(void *work);
}

/* Starts the system functions and the parts of the program. */
extern "C" void main_initGame() {
    volatile u16 *interruptsEnabled = (volatile u16 *)0x4000208;
    u16 old = *interruptsEnabled;
    *interruptsEnabled = 0;
    GX_DispOff();
    DWC_UTIL_SUB_DISPCNT &= ~DWC_UTIL_DISPLAY_ON;
    if (!OS_IsTickAvailable())
        OS_Terminate();
    if (!OS_IsAlarmAvailable())
        OS_Terminate();
    GX_VBlankIntr(0);
    FX_Init();
    FS_Init(-1);
    TP_Init();
    RTC_Init();
    GX_DispOff();
    DWC_UTIL_SUB_DISPCNT &= ~DWC_UTIL_DISPLAY_ON;
    DWCi_ClearVram();
    DWCi_HEAPlInit(gDwcUtilMain.work);
    DWCi_ITRlIntr();
    DWCi_TSKlInit();
    DWCi_ARClInit();
    DWCi_IPTlInit();
    DWCi_EFFlInit();
    void *work = DWCi_HEAPlAllocEx(0x700, 32);
    DWC_BM_Init(work);
    DWCi_HEAPlFree_(&work);
}
