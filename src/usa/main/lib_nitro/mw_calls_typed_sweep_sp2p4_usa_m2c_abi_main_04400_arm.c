/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define exit main_020a79c8_usa_m2c_abi_sweep_sp2p4_natural
#define gExitWork target_021ddc70
#define __exit target_020a7a14
#define __destroy_global_chain target_020b5ed0
/* NAMES END */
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
