/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PM_ForceToPowerOff main_0209bbe4_usa_ghidra
#define PMi_ForceToPowerOff target_0209bb98
#define OS_DisableInterrupts target_02094b6c
#define SVC_WaitByLoop target_02094bdc
#define OS_Halt target_02094ed0
#define MI_StopAllDma target_02095308
/* NAMES END */
#include "wwdiy/nitro_libs.h"

extern u32 PMi_ForceToPowerOff(void);
extern u32 OS_DisableInterrupts(void);
extern void SVC_WaitByLoop(u32 count);
extern void OS_Halt(void);
extern void MI_StopAllDma(void);

/* Switches the DS off and stops here until it is. */
void PM_ForceToPowerOff(void) {
    while (PMi_ForceToPowerOff() != 0) {
        SVC_WaitByLoop(0xA3A47);
    }
    OS_DisableInterrupts();
    MI_StopAllDma();
    do {
        OS_Halt();
    } while (TRUE);
}
