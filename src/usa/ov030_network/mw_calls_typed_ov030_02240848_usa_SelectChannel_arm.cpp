/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define dwc_mov_wh_SelectChannel ov030_02240848_usa_SelectChannel
#define gMovWh target_022557c4
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* Chooses one of the channels in `mask` (bit 0: channel 1) at random. */
extern "C" short dwc_mov_wh_SelectChannel(u16 mask)
{
    short last = 0;
    u16 count = 0;
    for (short i = 0; i < 16; i++) {
        if (mask & (1 << i)) {
            last = i + 1;
            ++count;
        }
    }
    if (count <= 1)
        return last;
    gMovWh.work->seed = gMovWh.work->seed * 0x10dcd + 12345;
    u16 skip = (count * (gMovWh.work->seed & 255)) >> 8;
    for (short i = 0; i < 16; mask >>= 1, i++) {
        if (mask & 1) {
            if (!skip)
                return i + 1;
            --skip;
        }
    }
    return 0;
}
