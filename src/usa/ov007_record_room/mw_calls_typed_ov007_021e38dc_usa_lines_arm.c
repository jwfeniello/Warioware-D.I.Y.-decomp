/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlayPreviousRecord ov007_021e38dc_usa_lines
#define LoadPlaylistRecord target_021e2be8
#define InitTempoTiming target_020346e8
#define DrawRecordCardLabels target_021e30b0
#define StopRecordPlayback target_021e3714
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
extern void ScrollSelectedRecordIntoView();
extern void SetRecordBeatSpeed();

/* Goes to the previous record (the same one when it repeats); at the first
 * record it only rewinds. Loads the record and fills the card, or stops
 * playback if it cannot be loaded, then rewinds.
 * arg1-arg3 are not used; LoadPlaylistRecord is passed two more
 * arguments than it takes, as the retail call does (r2 holds
 * player + 0x11000 there). */
void PlayPreviousRecord(RecordPlayer *player,int arg1,int arg2,int arg3)
{
  int loaded;

  if (player->repeatMode != RECORD_REPEAT_ONE) {
    player->current = player->current + -1;
  }
  if (player->current < 0) {
    player->current = 0;
    InitTempoTiming(&player->timing,0);
    return;
  }
  loaded = LoadPlaylistRecord(player,player->order[player->current],
                              (int)((byte *)player + 0x11000),arg3);
  if (!(loaded == 0)) {
    DrawRecordCardLabels(player);
    player->timing.option = (uint)(byte)player->record->song.option;
    /* Never true: the tempo is read unsigned. */
    if ((byte)player->record->song.tempo == 0xffffffff) {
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
  InitTempoTiming(&player->timing,0);
  ScrollSelectedRecordIntoView(player);
  return;
}
