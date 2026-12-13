/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GrabRecordVolumeKnob ov007_021e2094_usa_sprite_points
#define gTouchInput target_020c97d8
#define GetTouchPosition target_020059b4
#define ActivateButtonAndPlaySound target_02037bd4
#define PlaySoundEffect target_02005ba4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/record_player.h"

extern SceneCallback gRecordPlayerCallbacks[];
extern int gTouchInput;
extern void ActivateButtonAndPlaySound(), PlaySoundEffect();
extern u16 *GetTouchPosition();

/* Press handler of the volume knob: starts dragging it
 * (RECORD_CB_DRAG_VOLUME every frame, RECORD_CB_RELEASE_VOLUME on release)
 * and keeps the touch point and the knob's x. */
void GrabRecordVolumeKnob(RecordPlayer *player, RecordSprite *knob) {
    ActivateButtonAndPlaySound(player, knob, 0, 1, 0);
    RECORD_SET_CALLBACK(knob->release, RECORD_CB_RELEASE_VOLUME);
    RECORD_SET_CALLBACK(knob->step, RECORD_CB_DRAG_VOLUME);
    player->touchX = GetTouchPosition(&gTouchInput)[0];
    player->touchY = GetTouchPosition(&gTouchInput)[1];
    player->volumeKnobX = knob->x;
    PlaySoundEffect(player->sound, RECORD_SOUND_KNOB_GRAB);
}
