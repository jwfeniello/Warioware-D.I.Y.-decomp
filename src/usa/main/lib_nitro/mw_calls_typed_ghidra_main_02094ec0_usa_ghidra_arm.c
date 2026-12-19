/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OS_Terminate main_02094ec0_usa_ghidra
#define OS_DisableInterrupts target_02094b6c
#define OS_Halt target_02094ed0
/* NAMES END */
#include "wwdiy/nitro_libs.h"

extern u32 OS_DisableInterrupts(void);
extern void OS_Halt(void);

/* Stops the program for good; the library does this on fatal errors. */
void OS_Terminate(void) {
    do {
        OS_DisableInterrupts();
        OS_Halt();
    } while (TRUE);
}
