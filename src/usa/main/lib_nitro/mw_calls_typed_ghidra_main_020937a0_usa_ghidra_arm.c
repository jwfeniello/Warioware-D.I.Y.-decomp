/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OSi_IdleThreadProc main_020937a0_usa_ghidra
#define OS_EnableInterrupts target_02094b58
#define OS_Halt target_02094ed0
/* NAMES END */
#include "wwdiy/nitro_libs.h"

extern void OS_EnableInterrupts(void);
extern void OS_Halt(void);

/* The idle thread: sleeps until the next interrupt, again and again. */
void OSi_IdleThreadProc(void) {
    OS_EnableInterrupts();
    do {
        OS_Halt();
    } while (TRUE);
}
