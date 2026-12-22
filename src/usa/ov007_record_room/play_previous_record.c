typedef int s32;

typedef unsigned int uint;
typedef unsigned char byte;
#include "wwdiy/record_player.h"
#include "wwdiy/decls/main_game_systems.h"
extern s32 LoadPlaylistRecord();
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
    player->current += -1;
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
