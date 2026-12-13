/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartRecordListPageScroll ov007_021e1e5c_usa_StartRecordListPageScroll
#define gTouchInput target_020c97d8
#define GetTouchPosition target_020059b4
#define PlaySoundEffect target_02005ba4
/* NAMES END */
#include "wwdiy/record_player.h"
typedef unsigned char u8;
extern "C" {
extern u8 gTouchInput[];
extern SceneCallback gRecordPlayerCallbacks[];
unsigned short *GetTouchPosition(void *);
void PlaySoundEffect(void *, int);
}

/* Press handler of the scroll bar's track: scrolls the list a page (five
 * rows) toward the touch, above or below the thumb, and repeats that while
 * the track is held (RECORD_CB_REPEAT_PAGE). */
extern "C" void StartRecordListPageScroll(RecordPlayer *player,
                                          RecordSprite *control) {
  int y = GetTouchPosition(gTouchInput)[1];
  int top = player->list[RECORD_LIST_THUMB_TOP].y;
  int bottom = player->list[RECORD_LIST_THUMB_BOTTOM].y;
  RECORD_SET_CALLBACK(control->release, RECORD_CB_CLEAR_B);
  RECORD_SET_CALLBACK(control->leave, RECORD_CB_CLEAR);
  RECORD_SET_CALLBACK(control->step, RECORD_CB_REPEAT_PAGE);
  if (y < top) {
    player->scrollTarget -= RECORD_PAGE_SCROLL;
    if (player->scrollTarget < 0)
      player->scrollTarget = 0;
    player->scrollFrames = RECORD_SCROLL_FRAMES;
    player->scrollFrom = player->scroll;
  } else if (y > bottom) {
    player->scrollTarget += RECORD_PAGE_SCROLL;
    if (player->scrollTarget > player->scrollMax)
      player->scrollTarget = player->scrollMax;
    player->scrollFrames = RECORD_SCROLL_FRAMES;
    player->scrollFrom = player->scroll;
  }
  player->repeatDelay = RECORD_REPEAT_DELAY;
  PlaySoundEffect(player->sound, RECORD_SOUND_SCROLL);
}
