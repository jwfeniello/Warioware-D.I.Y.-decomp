#include "wwdiy/nitro_libs.h"

extern void __destroy_global_chain(void);
extern void __exit(int status);
extern ExitWork gExitWork;

/* Ends the program: destroys the global objects, closes the files, then runs
 * the atexit functions in __exit. */
void exit(int status) {
    if (!gExitWork.aborting) {
        __destroy_global_chain();
        if (gExitWork.closeFiles != NULL) {
            gExitWork.closeFiles();
            gExitWork.closeFiles = NULL;
        }
    }
    __exit(status);
}
