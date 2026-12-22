typedef unsigned int u32;
typedef int s32;

typedef unsigned int uint;
typedef unsigned char byte;
#include "wwdiy/record_player.h"
#include "wwdiy/decls/main_game_systems.h"
extern s32 LoadPlaylistRecord();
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
