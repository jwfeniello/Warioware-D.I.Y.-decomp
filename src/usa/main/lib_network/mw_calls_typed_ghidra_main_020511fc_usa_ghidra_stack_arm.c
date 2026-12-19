/* GameSpy common: allocation through the callback of gsiMemoryCallbacksSet. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gsimalloc main_020511fc_usa_ghidra_stack
#define gNonport target_021cca7c
#define gsiMemoryCallbacksSet target_020511e0
/* NAMES END */
#include "wwdiy/gamespy.h"

extern GSNonportState gNonport;

void *gsimalloc(unsigned int size)
{
    return (*gNonport.mallocCallback)(size);
}
