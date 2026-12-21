#include "wwdiy/record_player.h"
typedef unsigned char u8;
extern "C" {
extern u8 gTouchInput[];
extern SceneCallback gRecordPlayerCallbacks[];
void ShowButtonStateAndPlaySound(void *, void *, int, int, int);
unsigned short *GetTouchPosition(void *);
void PlaySoundEffect(void *, int);
void StopRecordVoices(RecordPlayer *);
}

/* Press handler of the position knob: starts dragging it
 * (RECORD_CB_DRAG_POSITION every frame, RECORD_CB_RELEASE_POSITION on
 * release). It ends the gap before a record and stops the voices. */
extern "C" void GrabRecordPositionKnob(RecordPlayer *player, RecordSprite *knob) {
  ShowButtonStateAndPlaySound(player, knob, 0, 1, 0);
  RECORD_SET_CALLBACK(knob->release, RECORD_CB_RELEASE_POSITION);
  RECORD_SET_CALLBACK(knob->step, RECORD_CB_DRAG_POSITION);
  player->touchX = GetTouchPosition(gTouchInput)[0];
  player->touchY = GetTouchPosition(gTouchInput)[1];
  player->positionKnobX = knob->x;
  player->positionHeld = 1;
  player->gapTime = 0;
  StopRecordVoices(player);
  PlaySoundEffect(player->sound, RECORD_SOUND_KNOB_GRAB);
  player->positionTickX = -1;
}
