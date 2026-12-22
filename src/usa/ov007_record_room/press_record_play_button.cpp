#include "wwdiy/record_player.h"
#include "wwdiy/decls/main_display.h"
#include "wwdiy/decls/main_game_systems.h"
#include "wwdiy/decls/main_graphics.h"
extern "C" {
extern SceneCallback gRecordPlayerCallbacks[];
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
