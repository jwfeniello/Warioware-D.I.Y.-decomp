/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define __register_atexit main_020b6888_usa_context
#define gAtExitNodeCount target_021de1c4
#define __register_global_object target_020b649c
#define gAtExitNodes target_021de1c8
/* NAMES END */
#include "wwdiy/nitro_libs.h"

/* An entry in the list of global objects. */
typedef struct GlobalObject {
    u32 words[3];
} GlobalObject;

#define ATEXIT_FUNCTIONS 64

extern void __register_global_object(void *object, void *destructor, GlobalObject *entry);
extern GlobalObject gAtExitNodes[ATEXIT_FUNCTIONS];
extern s32 gAtExitNodeCount;

/* Has a function called at the end of the program; -1 when all 64 places are
 * taken. It goes into the list of global objects as a destructor without an
 * object. */
int __register_atexit(void (*function)(void)) {
    GlobalObject *entry;

    if (gAtExitNodeCount == ATEXIT_FUNCTIONS) {
        return -1;
    }
    entry = &gAtExitNodes[gAtExitNodeCount];
    gAtExitNodeCount++;
    __register_global_object(NULL, function, entry);
    return 0;
}
