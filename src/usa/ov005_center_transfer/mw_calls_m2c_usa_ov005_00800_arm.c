/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetNoteDate ov005_02202e78_usa_m2c
#define SetNoteCount ov005_02202ec4_usa_m2c
#define UpdateNote target_02202f1c
/* NAMES END */
#include "wwdiy/center_exchange.h"

 UpdateNote();

/* The note beside the case shows "Available until" month and day. If it is
 * there already it slides out first and comes back with the new text. */
void SetNoteDate(CenterScene *scene, signed char month, signed char day) {
    int slidesIn;

    scene->untilMonth = month;
    scene->untilDay = day;
    scene->shippedCount = -1;
    if (((unsigned int) (scene->shelfInfoList.flags << 0x1C) >> 0x1F) == 0) {
        slidesIn = 1;
    } else {
        slidesIn = 0;
    }
    UpdateNote(scene, slidesIn);
    scene->noteChanged = 1;
}

/* The same for "#Shipped", how often the product was received (0-999). */
void SetNoteCount(CenterScene *scene, int count) {
    int shown;
    int slidesIn;

    shown = count;
    if (shown > 999) {
        shown = 999;
    }
    if (shown < 0) {
        shown = 0;
    }
    scene->shippedCount = shown;
    if (((unsigned int) (scene->shelfInfoList.flags << 0x1C) >> 0x1F) == 0) {
        slidesIn = 1;
    } else {
        slidesIn = 0;
    }
    UpdateNote(scene, slidesIn);
    scene->noteChanged = 1;
}
