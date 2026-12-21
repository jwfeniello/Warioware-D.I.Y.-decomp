typedef unsigned short u16;
#include "wwdiy/record_dj.h"

extern int gTouchInput;
extern void ShowButtonStateAndPlaySound(), PlaySoundEffect();
extern u16 *GetTouchPosition();

/* Press handler of the effect knob (RECORD_DJ_CB_GRAB_EFFECT): the knob
 * follows the stylus up and down (RECORD_DJ_CB_DRAG_EFFECT) until it is
 * lifted (RECORD_DJ_CB_RELEASE_EFFECT); keeps where the touch and the
 * knob started. */
void GrabRecordDjEffectKnob(RecordDj *dj, RecordDjSprite *knob) {
    ShowButtonStateAndPlaySound(dj, knob, 0, 1, 0);
    RECORD_DJ_SET_CALLBACK(knob->release, RECORD_DJ_CB_RELEASE_EFFECT);
    RECORD_DJ_SET_CALLBACK(knob->step, RECORD_DJ_CB_DRAG_EFFECT);
    dj->touchX = GetTouchPosition(&gTouchInput)[0];
    dj->touchY = GetTouchPosition(&gTouchInput)[1];
    dj->effectKnobY = knob->y;
    PlaySoundEffect(dj->sound, RECORD_DJ_SOUND_KNOB_GRAB);
}
