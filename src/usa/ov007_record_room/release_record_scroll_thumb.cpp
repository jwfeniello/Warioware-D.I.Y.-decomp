#include "wwdiy/record_player.h"
extern "C" {
extern SceneCallback gNoCallback;
void SetEntryAnimation(void *, int, int), StopSoundEffect(void *, int),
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
  StopSoundEffect(player->sound, 8);
  PlaySoundEffect(player->sound, RECORD_SOUND_THUMB_RELEASE);
}
