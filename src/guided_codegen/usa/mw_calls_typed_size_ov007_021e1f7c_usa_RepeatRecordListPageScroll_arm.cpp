/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RepeatRecordListPageScroll ov007_021e1f7c_usa_RepeatRecordListPageScroll
#define PlaySoundEffect target_02005ba4
#define gTouchInput target_020c97d8
#define GetTouchPosition target_020059b4
/* NAMES END */
#include "wwdiy/record_player.h"
typedef unsigned char u8;
extern "C" {
extern u8 gTouchInput[];
unsigned short *GetTouchPosition(void *);
void PlaySoundEffect(void *, int);
}

/* Called every frame while the scroll bar's track is held: every
 * RECORD_REPEAT_DELAY + 1 frames it scrolls another page toward the touch. */
extern "C" void RepeatRecordListPageScroll(RecordPlayer *player) {
  if (--player->repeatDelay >= 0)
    return;
  int y = GetTouchPosition(gTouchInput)[1];
  int top = player->list[RECORD_LIST_THUMB_TOP].y;
  int bottom = player->list[RECORD_LIST_THUMB_BOTTOM].y;
  if (y < top) {
    player->scrollTarget -= RECORD_PAGE_SCROLL;
    if (player->scrollTarget < 0)
      player->scrollTarget = 0;
    player->scrollFrames = RECORD_SCROLL_FRAMES;
    player->scrollFrom = player->scroll;
    PlaySoundEffect(player->sound, RECORD_SOUND_SCROLL);
  } else if (y > bottom) {
    player->scrollTarget += RECORD_PAGE_SCROLL;
    if (player->scrollTarget > player->scrollMax)
      player->scrollTarget = player->scrollMax;
    player->scrollFrames = RECORD_SCROLL_FRAMES;
    player->scrollFrom = player->scroll;
    PlaySoundEffect(player->sound, RECORD_SOUND_SCROLL);
  }
  player->repeatDelay = RECORD_REPEAT_DELAY;
}
