#include "wwdiy/nitro_libs.h"
#include "wwdiy/decls/main_lib_nitro.h"

extern int raise(int signal);
extern ExitWork gExitWork;

#define SIGABRT 1

/* Ends the program after an error: raises the signal and leaves the atexit
 * functions out. */
void abort(void) {
    raise(SIGABRT);
    gExitWork.aborting = TRUE;
    exit(1);
}
