#include "wwdiy/nitro_libs.h"
#include "wwdiy/decls/main_lib_nitro.h"


/* The idle thread: sleeps until the next interrupt, again and again. */
void OSi_IdleThreadProc(void) {
    OS_EnableInterrupts();
    do {
        OS_Halt();
    } while (TRUE);
}
