/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_QUElFormEx ov030_02242854_usa_m2c_sweep_sp2p4_natural_s
#define DWCi_QUElForm target_02242820
/* NAMES END */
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
