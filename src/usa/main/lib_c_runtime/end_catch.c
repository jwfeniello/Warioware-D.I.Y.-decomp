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
