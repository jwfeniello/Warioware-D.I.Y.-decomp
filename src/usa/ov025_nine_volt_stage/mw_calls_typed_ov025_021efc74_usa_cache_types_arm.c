/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PushNineVoltBlock ov025_021efc74_usa_cache_types
#define GetDisplayObjectY target_0200eeec
/* NAMES END */
#include "wwdiy/nine_volt_stage.h"

short GetDisplayObjectY(StageSprite *sprite);

/* Keeps the block on 9-Volt's head: it hangs at y 64 until a jump brings him
 * up to y 104, then it is pushed up with him, 40 pixels above. */
void PushNineVoltBlock(NineVoltStage *stage) {
    /* stage->block.y, with the address split the way the original code
     * computes it. */
    unsigned char *page;
    int y;

    if ((int)GetDisplayObjectY(&stage->nineVolt) > 104) {
        page = (unsigned char *)stage + 0x43000;
        y = 64;
    } else {
        y = GetDisplayObjectY(&stage->nineVolt) - 40;
        page = (unsigned char *)stage + 0x43000;
    }
    *(short *)(page + 0x52) = y;
}
