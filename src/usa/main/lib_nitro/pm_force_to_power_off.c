#include "wwdiy/nitro_libs.h"
#include "wwdiy/decls/main_lib_nitro.h"

extern u32 PMi_ForceToPowerOff(void);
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
