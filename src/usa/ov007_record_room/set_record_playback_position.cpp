#include "wwdiy/record_player.h"
#include "wwdiy/decls/main_game_systems.h"
#include "wwdiy/decls/main_system.h"
typedef unsigned char u8;
extern "C" {
extern u8 gTouchInput[];
void SeekTempoTiming(MusicTiming *, int);
}

/* Press handler of the position bar: moves playback to the place touched.
 * The timing restarts at 0 and is advanced to that place in four steps,
 * then until its step no longer changes. Ends a gap before a record. */
extern "C" void SetRecordPlaybackPosition(RecordPlayer *player) {
  int x = *GetTouchPosition(gTouchInput);
  if (x > RECORD_POSITION_RIGHT)
    x = RECORD_POSITION_RIGHT;
  if (x < RECORD_POSITION_LEFT)
    x = RECORD_POSITION_LEFT;
  RecordFile *record = player->record;
  int duration = ((u8)record->song.pattern_count * MUSIC_PATTERN_TIME) / 512;
  int fraction = ((x - RECORD_POSITION_LEFT) << 12) / RECORD_POSITION_WIDTH;
  int frames = duration * fraction;
  int step = ((frames / 8) / ((u8)record->song.tempo * 10 + 60)) * 120;
  InitTempoTiming(&player->timing, 0);
  for (int i = 0; i < 4; i++)
    SeekTempoTiming(&player->timing, step / 4);
  int previous;
  do {
    previous = player->timing.step;
    SeekTempoTiming(&player->timing, 0);
  } while (previous != player->timing.step);
  player->gapTime = 0;
}
