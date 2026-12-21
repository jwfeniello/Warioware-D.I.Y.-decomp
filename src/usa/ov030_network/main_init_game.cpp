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
