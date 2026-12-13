/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DragRecordScrollThumb ov007_021e1b84_usa_DragRecordScrollThumb
#define gTouchInput target_020c97d8
#define GetTouchPosition target_020059b4
#define PlaySoundEffect target_02005ba4
#define PlaySoundEffectAlt target_02005bb0
#define SetControlPositionAndRefresh target_0200ef44
/* NAMES END */
#include "wwdiy/record_player.h"
typedef unsigned char u8;
extern "C" {
extern u8 gTouchInput[];
unsigned short *GetTouchPosition(void *);
void PlaySoundEffect(void *, int), PlaySoundEffectAlt(void *, int),
    SetControlPositionAndRefresh(void *, short, short);
}

/* Called every frame while the scroll thumb is held: moves the thumb with
 * the stylus inside its range, scrolls the list to the matching position,
 * keeps the play marker on the current record's row, and starts or stops
 * the thumb's move sound as it moves or stops. */
extern "C" void DragRecordScrollThumb(RecordPlayer *player) {
  int touch = GetTouchPosition(gTouchInput)[1];
  int y = player->thumbY + (touch - player->touchY);
  int top = player->thumbPieceY[0], range = player->thumbRange,
      bottom = top + range;
  if (y < top)
    y = top;
  if (y > bottom)
    y = bottom;
  int old = player->scrollTarget;
  int ratio = ((y - top) << 12) / range;
  int pos = player->scrollMax * ratio / 4096;
  player->scroll = pos;
  player->scrollTarget = pos;
  int offset = player->scroll;
  int index = player->order[player->current];
  SetControlPositionAndRefresh(&player->list[RECORD_LIST_PLAY_MARKER], RECORD_MARKER_X,
                  (index - offset / RECORD_ROW_HEIGHT) * RECORD_ROW_HEIGHT +
                      RECORD_LIST_TOP - offset % RECORD_ROW_HEIGHT);
  if (!player->thumbStill) {
    if (old == player->scrollTarget) {
      PlaySoundEffectAlt(player->sound, 1);
      player->thumbStill = 1;
    }
  } else if (old != player->scrollTarget) {
    PlaySoundEffect(player->sound, RECORD_SOUND_THUMB_MOVE);
    player->thumbStill = 0;
  }
  for (int i = 0; i < RECORD_THUMB_PIECES; i++)
    player->list[RECORD_LIST_THUMB + i].y = player->thumbPieceY[i];
  player->list[RECORD_LIST_THUMB_TOP].y = player->list[RECORD_LIST_THUMB].y - 2;
  player->list[RECORD_LIST_THUMB_BOTTOM].y = player->list[RECORD_LIST_THUMB + 8].y + 2;
  short delta = y - player->thumbPieceY[0];
  for (int i = 0; i < RECORD_THUMB_PIECES; i++)
    player->list[RECORD_LIST_THUMB + i].y = delta + player->list[RECORD_LIST_THUMB + i].y;
  player->list[RECORD_LIST_THUMB_TOP].y += delta;
  player->list[RECORD_LIST_THUMB_BOTTOM].y += delta;
}
