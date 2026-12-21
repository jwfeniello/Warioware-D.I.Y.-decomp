#include "wwdiy/record_player.h"
extern "C" {
extern SceneCallback gRecordPlayerCallbacks[];
void SetSpriteAnimationIndex(void *, int);
void SetEntryAnimation(void *, int, int);
}

/* Stops playback: the play button shows and acts as the play button again
 * (RECORD_CB_PLAY) and the playing animations stop. */
extern "C" void StopRecordPlayback(RecordPlayer *player) {
  SetEntryAnimation(&player->buttons[RECORD_BUTTON_PLAY], 2, 0);
  RECORD_SET_CALLBACK(player->buttons[RECORD_BUTTON_PLAY].press, RECORD_CB_PLAY);
  SetSpriteAnimationIndex(player->display[RECORD_DISPLAY_KNOB].image, RECORD_KNOB_STOPPED);
  SetEntryAnimation(&player->list[RECORD_LIST_HIGHLIGHT], 0, 0);
  SetEntryAnimation(&player->playingSprite, 0, 0);
  SetEntryAnimation(&player->beatSprites[0], 0, 0);
  SetEntryAnimation(&player->beatSprites[1], 0, 0);
  player->playing = 0;
}
