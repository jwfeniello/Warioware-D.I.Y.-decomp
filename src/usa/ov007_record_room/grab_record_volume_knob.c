typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/record_player.h"

extern SceneCallback gRecordPlayerCallbacks[];
extern int gTouchInput;
extern void ShowButtonStateAndPlaySound(), PlaySoundEffect();
extern u16 *GetTouchPosition();

/* Press handler of the volume knob: starts dragging it
 * (RECORD_CB_DRAG_VOLUME every frame, RECORD_CB_RELEASE_VOLUME on release)
 * and keeps the touch point and the knob's x. */
void GrabRecordVolumeKnob(RecordPlayer *player, RecordSprite *knob) {
    ShowButtonStateAndPlaySound(player, knob, 0, 1, 0);
    RECORD_SET_CALLBACK(knob->release, RECORD_CB_RELEASE_VOLUME);
    RECORD_SET_CALLBACK(knob->step, RECORD_CB_DRAG_VOLUME);
    player->touchX = GetTouchPosition(&gTouchInput)[0];
    player->touchY = GetTouchPosition(&gTouchInput)[1];
    player->volumeKnobX = knob->x;
    PlaySoundEffect(player->sound, RECORD_SOUND_KNOB_GRAB);
}
