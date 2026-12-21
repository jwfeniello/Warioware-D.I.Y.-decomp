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
