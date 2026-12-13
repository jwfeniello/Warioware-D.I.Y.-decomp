/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseRecordScrollThumb ov007_021e1d68_usa_ReleaseRecordListDrag
#define SetEntryAnimation target_02011960
#define gNoCallback target_020bfc00
#define PlaySoundEffectAlt target_02005bb0
#define PlaySoundEffect target_02005ba4
/* NAMES END */
#include "wwdiy/record_player.h"
extern "C" {
extern SceneCallback gNoCallback;
void SetEntryAnimation(void *, int, int), PlaySoundEffectAlt(void *, int),
    PlaySoundEffect(void *, int);
}

/* Release handler of the scroll thumb: ends the drag, scrolls to the
 * nearest whole row and shows the thumb released. */
extern "C" void ReleaseRecordScrollThumb(RecordPlayer *player, RecordSprite *thumb) {
  thumb->release = gNoCallback;
  thumb->step = gNoCallback;
  player->thumbHeld = 0;
  int r = player->scrollTarget % RECORD_ROW_HEIGHT;
  if (r < 7)
    player->scrollTarget -= r;
  else
    player->scrollTarget += RECORD_ROW_HEIGHT - r;
  player->scrollFrames = RECORD_SCROLL_FRAMES;
  player->scrollFrom = player->scroll;
  for (int i = 0; i < RECORD_THUMB_PIECES; i++)
    SetEntryAnimation(&player->list[RECORD_LIST_THUMB + i], 0, 0);
  SetEntryAnimation(&player->list[RECORD_LIST_THUMB_TOP], 0, 0);
  SetEntryAnimation(&player->list[RECORD_LIST_THUMB_BOTTOM], 0, 0);
  PlaySoundEffectAlt(player->sound, 8);
  PlaySoundEffect(player->sound, RECORD_SOUND_THUMB_RELEASE);
}
