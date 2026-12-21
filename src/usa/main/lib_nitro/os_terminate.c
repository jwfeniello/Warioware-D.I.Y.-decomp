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
