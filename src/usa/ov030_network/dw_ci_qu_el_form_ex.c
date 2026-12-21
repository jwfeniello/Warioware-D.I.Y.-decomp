#include "wwdiy/dwc_move.h"

/* A ring that starts full: with `count` items of `stride` bytes. */
UtilStack *DWCi_QUElFormEx(int count, void *first, int stride)
{
    int i;
    u8 *item;
    UtilStack *stack;

    item = first;
    stack = DWCi_QUElForm(count);
    i = 0;
    if (count > 0) {
        do {
            void **place = (void **)stack + i; /* the items start one word later */
            i++;
            place[1] = item;
            item += stride;
        } while (i < count);
    }
    stack->tail = count;
    return stack;
}
