#include "wwdiy/record_player.h"

typedef unsigned char u8;

extern "C" {
extern SceneCallback gNoCallback;
void StopSoundEffect(void *effects, int sound);
void PlaySoundEffect(void *effects, int sound);
void SetControlVisibility(RecordSprite *, int visible);
void CopyRecordEntry(RecordEntry *to, const RecordEntry *from);
int LoadPlaylistRecord(RecordPlayer *, int index);
void DrawRecordCardLabels(RecordPlayer *);
void SetRecordBeatSpeed(RecordPlayer *);
void StopRecordPlayback(RecordPlayer *);
void InitTempoTiming(MusicTiming *, int);
}

/* Release handler of a dragged row of the record list (StartRecordRowDrag).
 * Dropped between two other rows (dropItem is not -1 and not where the row
 * was), the record moves there: the entries between shift by one place, each
 * starting 16 pixels off so that it slides into its new row, and the row
 * widgets go on showing the records they showed. Then the moved record is
 * loaded as the current one. */
extern "C" void DropRecordListRow(RecordPlayer *player, RecordSprite *row) {
  row->release = gNoCallback;
  row->step = gNoCallback;
  player->rowHeld = 0;
  StopSoundEffect(player->sound, 1);
  PlaySoundEffect(player->sound, RECORD_SOUND_ROW_DROP);
  for (int i = RECORD_LIST_DRAG_LABEL; i <= RECORD_LIST_DROP_MARKER; i++)
    SetControlVisibility(&player->list[i], 0);

  if (player->dropItem != -1) {
    if (player->dropItem == player->dragItem || player->dropItem == player->dragItem + 1)
      return;
    RecordEntry moved = player->playlist[player->dragItem];
    int i = player->dragItem;
    if (player->dropItem < i) {
      /* up: the rows between go down one place */
      for (; i > player->dropItem; i--) {
        CopyRecordEntry(&player->playlist[i], &player->playlist[i - 1]);
        player->rowOffsets[i] = -RECORD_ROW_HEIGHT;
      }
      CopyRecordEntry(&player->playlist[player->dropItem], &moved);
      player->rowOffsets[player->dropItem] =
          (player->dropItem - player->dragItem) * -RECORD_ROW_HEIGHT;
      if (player->dragItem > player->firstRow + RECORD_VISIBLE_ROWS) {
        for (int k = 0; k < RECORD_ROW_WIDGETS; k++) {
          if (player->rowItems[k] >= player->dropItem && player->rowItems[k] < player->dragItem)
            player->rowItems[k]++;
          if (player->rowItems[k] > player->firstRow + RECORD_VISIBLE_ROWS)
            player->rowItems[k] = player->dropItem;
        }
      } else {
        for (int k = 0; k < RECORD_ROW_WIDGETS; k++) {
          if (player->rowItems[k] >= player->dropItem && player->rowItems[k] < player->dragItem)
            player->rowItems[k]++;
          else if (player->dragItem == player->rowItems[k])
            player->rowItems[k] = player->dropItem;
        }
      }
      player->current = player->dropItem;
    } else {
      /* down: the rows between go up one place */
      for (; i < player->dropItem - 1; i++) {
        CopyRecordEntry(&player->playlist[i], &player->playlist[i + 1]);
        player->rowOffsets[i] = RECORD_ROW_HEIGHT;
      }
      CopyRecordEntry(&player->playlist[player->dropItem - 1], &moved);
      player->rowOffsets[player->dropItem - 1] =
          (player->dropItem - 1 - player->dragItem) * -RECORD_ROW_HEIGHT;
      if (player->dragItem < player->firstRow) {
        for (int k = 0; k < RECORD_ROW_WIDGETS; k++) {
          if (player->rowItems[k] <= player->dropItem - 1 && player->rowItems[k] > player->dragItem)
            player->rowItems[k]--;
          if (player->rowItems[k] >= player->firstRow + RECORD_VISIBLE_ROWS)
            player->rowItems[k] = player->dropItem - 1;
        }
      } else {
        for (int k = 0; k < RECORD_ROW_WIDGETS; k++) {
          if (player->rowItems[k] <= player->dropItem - 1 && player->rowItems[k] > player->dragItem)
            player->rowItems[k]--;
          else if (player->dragItem == player->rowItems[k])
            player->rowItems[k] = player->dropItem - 1;
        }
      }
      player->current = player->dropItem - 1;
    }
  }

  player->rowSettleFrames = 8;
  if (LoadPlaylistRecord(player, player->order[player->current])) {
    DrawRecordCardLabels(player);
    player->timing.option = (u8)player->record->song.option;
    /* read unsigned, so it is never -1 (RECORD_DEFAULT_BPM) */
    player->timing.bpm = (u8)player->record->song.tempo == -1
                             ? RECORD_DEFAULT_BPM
                             : (u8)player->record->song.tempo * 10 + 60;
    SetRecordBeatSpeed(player);
  } else {
    StopRecordPlayback(player);
  }
  InitTempoTiming(&player->timing, 0);
}
