/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GrabRecordDjPitchKnob ov027_021dfc94_usa_sprite_points
#define gTouchInput target_020c97d8
#define GetTouchPosition target_020059b4
#define ActivateButtonAndPlaySound target_02037bd4
#define PlaySoundEffect target_02005ba4
/* NAMES END */
typedef unsigned short u16;
#include "wwdiy/record_dj.h"

extern int gTouchInput;
extern void ActivateButtonAndPlaySound(), PlaySoundEffect();
extern u16 *GetTouchPosition();

/* Press handler of the pitch knob (RECORD_DJ_CB_GRAB_PITCH): the knob
 * follows the stylus (RECORD_DJ_CB_DRAG_PITCH) until it is lifted
 * (RECORD_DJ_CB_RELEASE_PITCH); keeps where the touch and the knob
 * started. */
void GrabRecordDjPitchKnob(RecordDj *dj, RecordDjSprite *knob) {
    ActivateButtonAndPlaySound(dj, knob, 0, 1, 0);
    RECORD_DJ_SET_CALLBACK(knob->release, RECORD_DJ_CB_RELEASE_PITCH);
    RECORD_DJ_SET_CALLBACK(knob->step, RECORD_DJ_CB_DRAG_PITCH);
    dj->touchX = GetTouchPosition(&gTouchInput)[0];
    dj->touchY = GetTouchPosition(&gTouchInput)[1];
    dj->pitchKnobX = knob->x;
    PlaySoundEffect(dj->sound, RECORD_DJ_SOUND_KNOB_GRAB);
}
