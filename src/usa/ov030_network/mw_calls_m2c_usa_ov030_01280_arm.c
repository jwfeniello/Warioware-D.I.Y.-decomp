/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_SETTINGlEnd ov030_0223c5c4_usa_m2c
#define scrollbar_stepBar ov030_0223be68_usa_m2c
#define scrollbar_playSound ov030_0223bdf0_usa_m2c
#define gDwcUtilScrollBar target_022557a0
#define FX_DivS32 target_0208f7e8
#define DWCi_HEAPlFree_ target_022438d8
#define gDwcUtilSettings target_022557a8
#define DWCi_SNDlSetVolume target_0223d204
#define DWCi_SNDlSetPitch target_0223d224
/* NAMES END */
#include "wwdiy/dwc_move.h"

void DWCi_SETTINGlEnd(void)
{
    DWCi_HEAPlFree_(&gDwcUtilSettings);
}

/* Notes which part of the scroll bar was pushed and how long until the next
 * step: shorter for 2. */
void scrollbar_stepBar(s8 part)
{
    s8 interval;

    gDwcUtilScrollBar->pushed = part;
    if (part == 2) {
        interval = 4;
    } else {
        interval = 6;
    }
    gDwcUtilScrollBar->interval = interval;
}

/* The sound of dragging the bar to `pos`: the farther it jumps, the louder
 * and higher, from 6 steps on at its full volume. */
void scrollbar_playSound(int pos)
{
    int volume;
    int pitch;
    int distance;

    distance = gDwcUtilScrollBar->pos - pos;
    if (distance < 0) {
        distance = 0 - distance;
    }
    if (distance < 2) {
        volume = 0;
    } else {
        volume = 127;
        if (distance < 6) {
            volume = FX_DivS32(127, 6 - distance);
        }
    }
    DWCi_SNDlSetVolume(volume);
    if (distance < 2) {
        pitch = -0x100;
    } else if (distance >= 6) {
        pitch = 0x100;
    } else {
        pitch = FX_DivS32(0x200, 6 - distance) - 0x100;
    }
    DWCi_SNDlSetPitch(0xFFFF, pitch);
}
