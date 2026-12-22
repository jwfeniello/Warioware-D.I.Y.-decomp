typedef unsigned short u16;
#include "wwdiy/record_dj.h"
#include "wwdiy/decls/main_game_systems.h"
#include "wwdiy/decls/main_system.h"

extern int gTouchInput;

/* Press handler of the volume knob (RECORD_DJ_CB_GRAB_VOLUME): the knob
 * follows the stylus (RECORD_DJ_CB_DRAG_VOLUME) until it is lifted
 * (RECORD_DJ_CB_RELEASE_VOLUME); keeps where the touch and the knob
 * started. */
void GrabRecordDjVolumeKnob(RecordDj *dj, RecordDjSprite *knob) {
    ShowButtonStateAndPlaySound(dj, knob, 0, 1, 0);
    RECORD_DJ_SET_CALLBACK(knob->release, RECORD_DJ_CB_RELEASE_VOLUME);
    RECORD_DJ_SET_CALLBACK(knob->step, RECORD_DJ_CB_DRAG_VOLUME);
    dj->touchX = GetTouchPosition(&gTouchInput)[0];
    dj->touchY = GetTouchPosition(&gTouchInput)[1];
    dj->volumeKnobX = knob->x;
    PlaySoundEffect(dj->sound, RECORD_DJ_SOUND_KNOB_GRAB);
}
