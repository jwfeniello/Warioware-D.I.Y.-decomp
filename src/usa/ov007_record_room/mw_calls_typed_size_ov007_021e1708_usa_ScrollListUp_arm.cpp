/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScrollRecordListUp ov007_021e1708_usa_ScrollListUp
#define PlaySoundEffect target_02005ba4
#define ShowButtonStateAndPlaySound target_02037bd4
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/record_player.h"
extern "C" {
extern SceneCallback gRecordPlayerCallbacks[];
void PlaySoundEffect(void *, int);
void ShowButtonStateAndPlaySound(void *, void *, int, int, int);
}

/* Press handler of the list's up arrow: scrolls the list one row up and
 * sets the arrow's callbacks so that holding it repeats the scroll
 * (RECORD_CB_REPEAT_UP every frame) until it is released. */
extern "C" void ScrollRecordListUp(RecordPlayer *player, RecordSprite *button) {
  PlaySoundEffect(player->sound, RECORD_SOUND_SCROLL);
  ShowButtonStateAndPlaySound(player, button, 0, 1, 0);
  RECORD_SET_CALLBACK(button->release, RECORD_CB_END_SCROLL_UP);
  RECORD_SET_CALLBACK(button->leave, RECORD_CB_END_SCROLL_UP_B);
  RECORD_SET_CALLBACK(button->step, RECORD_CB_REPEAT_UP);
  player->scrollTarget -= RECORD_ROW_HEIGHT;
  if (player->scrollTarget < 0)
    player->scrollTarget = 0;
  player->scrollFrames = RECORD_SCROLL_FRAMES;
  player->scrollFrom = player->scroll;
  player->repeatDelay = RECORD_ARROW_REPEAT_DELAY;
  PlaySoundEffect(player->sound, RECORD_SOUND_SCROLL);
}
