#include "wwdiy/nitro_libs.h"
#include "wwdiy/decls/main_lib_nitro.h"


/* Stops the program for good; the library does this on fatal errors. */
void OS_Terminate(void) {
    do {
        OS_DisableInterrupts();
        OS_Halt();
    } while (TRUE);
}
