/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlayNextRecord ov007_021e37d0_usa_semantic_lines
#define StopRecordPlayback target_021e3714
#define LoadPlaylistRecord target_021e2be8
#define InitTempoTiming target_020346e8
#define DrawRecordCardLabels target_021e30b0
#define BuildRecordPlayOrder target_021e3be4
#define ScrollSelectedRecordIntoView target_021e3f40
#define SetRecordBeatSpeed target_021e40bc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

typedef unsigned int uint;
typedef unsigned char byte;
#include "wwdiy/record_player.h"
extern s32 LoadPlaylistRecord();
extern void InitTempoTiming();
extern void DrawRecordCardLabels();
extern void StopRecordPlayback();
extern void BuildRecordPlayOrder();
extern void ScrollSelectedRecordIntoView();
extern void SetRecordBeatSpeed();

/* Goes to the next record, after a gap of RECORD_GAP_TIME (none when the
 * record repeats). After the last record playback stops when repeat is off,
 * and the order is built again (reshuffled) from the first record. Loads
 * the record and fills the card; stops playback if it cannot be loaded. */
void PlayNextRecord(RecordPlayer *player)
{
  int loaded;

  player->gapTime = RECORD_GAP_TIME;
  if (!(RECORD_REPEAT_ONE == player->repeatMode)) {
    player->current = player->current + 1;
  }
  else {
    player->gapTime = 0;
  }
  if (player->current >= player->playlistCount) {
    if (RECORD_REPEAT_OFF == player->repeatMode) {
      StopRecordPlayback(player);
      player->gapTime = 0;
    }
    player->current = 0;
    BuildRecordPlayOrder(player, player->shuffle);
  }
  loaded = LoadPlaylistRecord(player, player->order[player->current]);
  if (!(0 == loaded)) {
    DrawRecordCardLabels(player);
    player->timing.option = (uint)(byte)player->record->song.option;
    /* Never true: the tempo is read unsigned. */
    if (0xffffffff == (byte)player->record->song.tempo) {
      loaded = RECORD_DEFAULT_BPM;
    }
    else {
      loaded = (uint)(byte)player->record->song.tempo * 10 + 0x3c;
    }
    player->timing.bpm = loaded;
    SetRecordBeatSpeed(player);
  }
  else {
    StopRecordPlayback(player);
  }
  InitTempoTiming(&player->timing, 0);
  ScrollSelectedRecordIntoView(player);
  return;
}
