/* GameSpy common: allocation through the callback of gsiMemoryCallbacksSet. */
#include "wwdiy/gamespy.h"

extern GSNonportState gNonport;

void *gsimalloc(unsigned int size)
{
    return (*gNonport.mallocCallback)(size);
}
