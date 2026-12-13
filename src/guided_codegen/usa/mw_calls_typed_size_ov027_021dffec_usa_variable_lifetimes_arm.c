/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DragRecordDjEffectKnob ov027_021dffec_usa_variable_lifetimes
#define gTouchInput target_020c97d8
#define _s32_div_f target_020b3f68
#define GetTouchPosition target_020059b4
#define PlaySoundEffect target_02005ba4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef signed char s8;
#include "wwdiy/record_dj.h"

extern u8 target_0219f010[];
extern u8 gTouchInput[];
s32 _s32_div_f(s32, s32);
u16 * GetTouchPosition(u8 *);
void PlaySoundEffect(void *, s32);

/* Step callback of the effect knob while it is held (RECORD_DJ_CB_DRAG_EFFECT):
 * the knob follows the stylus up and down between y 142 and 178, which
 * sets effectLevel from 0x1000 (top) to 0 (bottom) and the effect level
 * byte of data_0219f010 (0-127). A tick sounds when the level crosses a
 * mark. */
void DragRecordDjEffectKnob(RecordDj *dj, RecordDjSprite *knob) {
    s32 y;
    s32 mark;
    s32 markLevel;
    u32 level;
    u32 previous;

    y = dj->effectKnobY + (GetTouchPosition(gTouchInput)[1] - dj->touchY);
    if (y > RECORD_DJ_EFFECT_BOTTOM) {
        y = RECORD_DJ_EFFECT_BOTTOM;
    }
    if (y < RECORD_DJ_EFFECT_TOP) {
        y = RECORD_DJ_EFFECT_TOP;
    }
    knob->y = (u16) y;
    previous = dj->effectLevel;
    dj->effectLevel = (u32) _s32_div_f((RECORD_DJ_EFFECT_BOTTOM - y) << 0xC, RECORD_DJ_EFFECT_HEIGHT);
    if (y <= RECORD_DJ_EFFECT_TOP) {
        dj->effectLevel = 0x1000;
    }
    if (y >= RECORD_DJ_EFFECT_BOTTOM) {
        dj->effectLevel = 0;
    }
    target_0219f010[RECORD_DJ_SYSTEM_EFFECT_LEVEL] = (s8) ((s32) (dj->effectLevel * 0x7F) >> 0xC);
    level = dj->effectLevel;
    if (previous == level) {
        return;
    }
    mark = 0;
    while (mark < RECORD_DJ_KNOB_TICKS) {
        markLevel = mark * RECORD_DJ_KNOB_TICK;
        if ((((s32) previous < markLevel) && ((s32) level >= markLevel)) || (((s32) previous >= markLevel) && ((s32) level < markLevel))) {
            PlaySoundEffect(dj->sound, RECORD_DJ_SOUND_KNOB_TICK);
            return;
        }
        mark += 1;
    }
    return;
}
