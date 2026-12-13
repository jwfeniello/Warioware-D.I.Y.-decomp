/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DragRecordDjVolumeKnob ov027_021dfb58_usa_variable_lifetimes
#define gTouchInput target_020c97d8
#define _s32_div_f target_020b3f68
#define GetTouchPosition target_020059b4
#define PlaySoundEffect target_02005ba4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
#include "wwdiy/record_dj.h"

extern u8 gTouchInput[];
s32 _s32_div_f(s32, s32);
u16 * GetTouchPosition(u8 *);
void PlaySoundEffect(void *, s32);

/* Step callback of the volume knob while it is held (RECORD_DJ_CB_DRAG_VOLUME):
 * the knob follows the stylus left and right between x 178 and 238, which
 * sets the volume from 0 to 0x1000. A tick sounds when the volume crosses
 * a mark. */
void DragRecordDjVolumeKnob(RecordDj *dj, RecordDjSprite *knob) {
    s32 mark;
    s32 markVolume;
    s32 x;
    u32 volume;
    u32 previous;

    x = dj->volumeKnobX + (*GetTouchPosition(gTouchInput) - dj->touchX);
    if (x > RECORD_DJ_VOLUME_RIGHT) {
        x = RECORD_DJ_VOLUME_RIGHT;
    }
    if (x < RECORD_DJ_VOLUME_LEFT) {
        x = RECORD_DJ_VOLUME_LEFT;
    }
    knob->x = (u16) x;
    previous = dj->volume;
    dj->volume = (u32) _s32_div_f((x - RECORD_DJ_VOLUME_LEFT) << 0xC, RECORD_DJ_VOLUME_WIDTH);
    if (x >= RECORD_DJ_VOLUME_RIGHT) {
        dj->volume = 0x1000;
    }
    if (x <= RECORD_DJ_VOLUME_LEFT) {
        dj->volume = 0;
    }
    volume = dj->volume;
    if (previous == volume) {
        return;
    }
    mark = 0;
    while (mark < RECORD_DJ_KNOB_TICKS) {
        markVolume = mark * RECORD_DJ_KNOB_TICK;
        if ((((s32) previous < markVolume) && ((s32) volume >= markVolume)) || (((s32) previous >= markVolume) && ((s32) volume < markVolume))) {
            PlaySoundEffect(dj->sound, RECORD_DJ_SOUND_KNOB_TICK);
            return;
        }
        mark += 1;
    }
    return;
}
