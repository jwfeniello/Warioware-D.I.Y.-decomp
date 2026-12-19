/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define __end__catch main_020b5e5c_usa_m2c_abi_sweep_sp2p4_natural
/* NAMES END */
#include "wwdiy/nitro_libs.h"

/* The end of a catch block: destroys the exception object. */
void __end__catch(CatchInfo *caught) {
    if (caught->object != NULL) {
        void (*destructor)(void *, int) = (void (*)(void *, int))caught->destructor;

        if (destructor != NULL) {
            destructor(caught->object, -1);
        }
    }
}
