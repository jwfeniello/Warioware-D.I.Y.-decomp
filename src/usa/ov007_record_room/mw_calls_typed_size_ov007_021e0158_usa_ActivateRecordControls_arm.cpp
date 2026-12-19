/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressRecordPlayButton ov007_021e0158_usa_ActivateRecordControls
#define SetEntryAnimation target_02011960
#define ShowButtonStateAndPlaySound target_02037bd4
#define SetSpriteAnimationIndex target_0200aa2c
#define ScrollSelectedRecordIntoView target_021e3f40
/* NAMES END */
#include "wwdiy/record_player.h"
extern "C" {
extern SceneCallback gRecordPlayerCallbacks[];
void ShowButtonStateAndPlaySound(void *, void *, int, int, int);
void SetSpriteAnimationIndex(void *, int);
void SetEntryAnimation(void *, int, int);
void ScrollSelectedRecordIntoView(RecordPlayer *);
}

/* Press handler of the play button: starts playback. The button becomes the
 * pause button (RECORD_CB_PAUSE), the position knob and the playing
 * sprites show their playing animations, and the list scrolls to the
 * current record. */
extern "C" void PressRecordPlayButton(RecordPlayer *player, RecordSprite *button) {
  ShowButtonStateAndPlaySound(player, button, 0, 1, 0);
  RECORD_SET_CALLBACK(button->press, RECORD_CB_PAUSE);
  SetSpriteAnimationIndex(player->display[RECORD_DISPLAY_KNOB].image, RECORD_KNOB_PLAYING);
  SetEntryAnimation(&player->list[RECORD_LIST_HIGHLIGHT], 0, 1);
  SetEntryAnimation(&player->playingSprite, 0, 1);
  SetEntryAnimation(&player->beatSprites[0], 0, 1);
  SetEntryAnimation(&player->beatSprites[1], 0, 1);
  player->playing = 1;
  ScrollSelectedRecordIntoView(player);
}
