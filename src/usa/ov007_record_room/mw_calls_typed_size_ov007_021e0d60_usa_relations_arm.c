/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectRecordListRow ov007_021e0d60_usa_relations
#define StartRecordRowDrag target_021e0e78
#define LoadPlaylistRecord target_021e2be8
#define PlaySoundEffect target_02005ba4
#define InitTempoTiming target_020346e8
#define StopRecordVoices target_021e2bb4
#define DrawRecordCardLabels target_021e30b0
#define SetRecordBeatSpeed target_021e40bc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

typedef unsigned int uint;
typedef unsigned char byte;
#include "wwdiy/record_player.h"
extern s32 LoadPlaylistRecord();
extern void PlaySoundEffect();
extern void InitTempoTiming();
extern void StartRecordRowDrag();
extern void StopRecordVoices();
extern void DrawRecordCardLabels();
extern void SetRecordBeatSpeed();

/* Press handler of a list row (list[RECORD_LIST_ROW_TOUCH + row]): makes the
 * record on that row current, loads it, fills the card and rewinds; then
 * starts dragging the row (StartRecordRowDrag). Nothing happens on an
 * empty row or while a row is being dragged. */
void SelectRecordListRow(RecordPlayer *player, RecordSprite *row)
{
  int item;
  int i;

  item = player->firstRow + ((byte)row->id - RECORD_LIST_ROW_TOUCH);
  if (item >= player->playlistCount) {
    return;
  }
  for (i = 0; i < player->playlistCount; i = i + 1) {
    if (player->order[i] == item) {
      player->current = i;
    }
  }
  if ('\0' != player->rowHeld) {
    return;
  }
  PlaySoundEffect(player->sound, RECORD_SOUND_SCROLL);
  StopRecordVoices(player);
  item = LoadPlaylistRecord(player, player->order[player->current]);
  if (0 != item) {
    DrawRecordCardLabels(player);
    player->timing.option = (uint)(byte)player->record->song.option;
    /* Never true: the tempo is read unsigned. */
    if (0xffffffff == (byte)player->record->song.tempo) {
      item = RECORD_DEFAULT_BPM;
    }
    else {
      item = (uint)(byte)player->record->song.tempo * 10 + 0x3c;
    }
    player->timing.bpm = item;
    InitTempoTiming(&player->timing, 0);
    SetRecordBeatSpeed(player);
  }
  StartRecordRowDrag(player, row);
  player->gapTime = 0;
  return;
}
