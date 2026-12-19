/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define abort main_020a78d0_usa_context
#define exit target_020a79c8
#define raise target_020ab2dc
#define gExitWork target_021ddc70
/* NAMES END */
#include "wwdiy/nitro_libs.h"

extern void exit(int status);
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
