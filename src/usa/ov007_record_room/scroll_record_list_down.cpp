typedef unsigned char u8;
#include "wwdiy/record_player.h"
#include "wwdiy/decls/main_game_systems.h"
#include "wwdiy/decls/main_system.h"
extern "C" {
extern SceneCallback gRecordPlayerCallbacks[];
}

/* Press handler of the list's down arrow: scrolls the list one row down,
 * at most to scrollMax, and repeats while it is held (RECORD_CB_REPEAT_DOWN). */
extern "C" void ScrollRecordListDown(RecordPlayer *player, RecordSprite *button) {
  PlaySoundEffect(player->sound, RECORD_SOUND_SCROLL);
  ShowButtonStateAndPlaySound(player, button, 0, 1, 0);
  RECORD_SET_CALLBACK(button->release, RECORD_CB_END_SCROLL_DOWN_B);
  RECORD_SET_CALLBACK(button->leave, RECORD_CB_END_SCROLL_DOWN);
  RECORD_SET_CALLBACK(button->step, RECORD_CB_REPEAT_DOWN);
  player->scrollTarget += RECORD_ROW_HEIGHT;
  if (player->scrollTarget > player->scrollMax)
    player->scrollTarget = player->scrollMax;
  player->scrollFrames = RECORD_SCROLL_FRAMES;
  player->scrollFrom = player->scroll;
  player->repeatDelay = RECORD_ARROW_REPEAT_DELAY;
  PlaySoundEffect(player->sound, RECORD_SOUND_SCROLL);
}
