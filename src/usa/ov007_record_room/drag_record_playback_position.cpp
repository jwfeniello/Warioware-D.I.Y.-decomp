#include "wwdiy/record_player.h"
typedef unsigned char u8;
extern "C" {
extern u8 gTouchInput[];
unsigned short *GetTouchPosition(void *);
void PlaySoundEffect(void *, int);
void InitTempoTiming(MusicTiming *, int), SeekTempoTiming(MusicTiming *, int);
}

/* Called every frame while the position knob is held: moves playback to
 * the knob's place (as SetRecordPlaybackPosition) and ticks when the knob
 * passes one of 24 marks. */
extern "C" void DragRecordPlaybackPosition(RecordPlayer *player) {
  int duration;
  int x = player->positionKnobX + (*GetTouchPosition(gTouchInput) - player->touchX);
  if (x > RECORD_POSITION_RIGHT)
    x = RECORD_POSITION_RIGHT;
  if (x < RECORD_POSITION_LEFT)
    x = RECORD_POSITION_LEFT;
  RecordFile *record = player->record;
  duration = ((u8)record->song.pattern_count * MUSIC_PATTERN_TIME) / 512;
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
  previous = player->positionTickX;
  if (previous != x && previous != -1) {
    int i = 0;
    while (i < 24) {
      /* The mark's x is mark + RECORD_POSITION_LEFT; folding the sum into
       * mark compiles differently. */
      int mark = (i * RECORD_POSITION_WIDTH) / 24;
      if ((previous < mark + RECORD_POSITION_LEFT && x >= mark + RECORD_POSITION_LEFT) ||
          (previous >= mark + RECORD_POSITION_LEFT && x < mark + RECORD_POSITION_LEFT)) {
        PlaySoundEffect(player->sound, RECORD_SOUND_KNOB_TICK);
        break;
      }
      i++;
    }
  }
  player->positionTickX = x;
}
