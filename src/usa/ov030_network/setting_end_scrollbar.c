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
