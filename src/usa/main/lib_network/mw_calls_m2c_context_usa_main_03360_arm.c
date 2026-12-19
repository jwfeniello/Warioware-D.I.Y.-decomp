/* NNS_Fnd: allocating from an expanded heap. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NNS_FndAllocFromExpHeapEx main_02087ec8_usa_context
#define expheap_AllocFromHead target_02087c30
#define expheap_AllocFromTail target_02087ce4
/* NAMES END */
#include "wwdiy/net_stack.h"

int expheap_AllocFromHead();
int expheap_AllocFromTail();

/* Allocates at least 1 byte, rounded up to 4. A negative alignment takes the
 * memory from the end of the heap. (The result is passed on.) */
void NNS_FndAllocFromExpHeapEx(void *heap, int size, int alignment) {
    int wanted;

    wanted = size;
    if (wanted == 0) {
        wanted = 1;
    }
    size = (wanted + 3) & ~3;
    if (alignment >= 0) {
        expheap_AllocFromHead(heap, size, alignment);
        return;
    }
    expheap_AllocFromTail(heap, size, 0 - alignment);
}
