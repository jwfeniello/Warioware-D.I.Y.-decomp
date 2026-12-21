/* NNS_Fnd: allocating from an expanded heap. */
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
