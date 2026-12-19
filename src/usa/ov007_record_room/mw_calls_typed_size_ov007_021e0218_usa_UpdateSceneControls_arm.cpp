/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressRecordPauseButton ov007_021e0218_usa_UpdateSceneControls
#define SetEntryAnimation target_02011960
#define ShowButtonStateAndPlaySound target_02037bd4
#define SetSpriteAnimationIndex target_0200aa2c
#define StopRecordVoices target_021e2bb4
/* NAMES END */
#include "wwdiy/record_player.h"
extern "C" {
extern SceneCallback gRecordPlayerCallbacks[];
void ShowButtonStateAndPlaySound(void *, void *, int, int, int);
void SetSpriteAnimationIndex(void *, int);
void SetEntryAnimation(void *, int, int);
void StopRecordVoices(RecordPlayer *);
}

/* Press handler of the play button while playing: pauses. The button
 * becomes the play button again (RECORD_CB_PLAY_B), the playing animations
 * stop and the voices are stopped; the position is kept. */
extern "C" void PressRecordPauseButton(RecordPlayer *player, RecordSprite *button) {
  ShowButtonStateAndPlaySound(player, button, 1, 1, 2);
  RECORD_SET_CALLBACK(button->press, RECORD_CB_PLAY_B);
  SetSpriteAnimationIndex(player->display[RECORD_DISPLAY_KNOB].image, RECORD_KNOB_STOPPED);
  SetEntryAnimation(&player->list[RECORD_LIST_HIGHLIGHT], 0, 0);
  SetEntryAnimation(&player->playingSprite, 0, 0);
  SetEntryAnimation(&player->beatSprites[0], 0, 0);
  SetEntryAnimation(&player->beatSprites[1], 0, 0);
  player->playing = 0;
  StopRecordVoices(player);
}
