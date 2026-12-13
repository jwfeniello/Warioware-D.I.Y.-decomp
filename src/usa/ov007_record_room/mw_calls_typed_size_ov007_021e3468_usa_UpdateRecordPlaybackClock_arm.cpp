/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateRecordPlaybackClock ov007_021e3468_usa_UpdateRecordPlaybackClock
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define GetSongLengthSeconds target_02031e90
/* NAMES END */
#include "wwdiy/record_player.h"
typedef unsigned char u8;
extern "C" {
void SetControlVisibility(void *, int), SetSpriteAnimationIndex(void *, short);
int GetSongLengthSeconds(MusicSong *);
}

/* Shows the time played (minutes and seconds, at most the record's length)
 * and moves the position knob to the place played. During the gap before a
 * record the clock counts the gap's seconds down instead and the gap sprite
 * shows. Without a record the clock shows 0:00. */
extern "C" void UpdateRecordPlaybackClock(RecordPlayer *player) {
  RecordFile *record = player->record;
  if (!record) {
    SetControlVisibility(&player->display[RECORD_DISPLAY_GAP], 0);
    SetSpriteAnimationIndex(player->display[RECORD_DISPLAY_CLOCK].image, RECORD_DIGIT_ANIMATION);
    SetSpriteAnimationIndex(player->display[RECORD_DISPLAY_CLOCK + 1].image, RECORD_DIGIT_ANIMATION);
    SetSpriteAnimationIndex(player->display[RECORD_DISPLAY_CLOCK + 2].image, RECORD_DIGIT_ANIMATION);
    return;
  }
  /* Probably position / ((tempo + 6) * 341) is the frame count. */
  int seconds = (player->timing.position / (((u8)record->song.tempo + 6) * 341)) / 60;
  if (seconds > GetSongLengthSeconds(&record->song))
    seconds = GetSongLengthSeconds(&player->record->song);
  int gap = player->gapTime;
  if (gap) {
    seconds = (gap / 4096) / 60 + 1;
    SetControlVisibility(&player->display[RECORD_DISPLAY_GAP], 1);
  } else
    SetControlVisibility(&player->display[RECORD_DISPLAY_GAP], 0);
  SetSpriteAnimationIndex(player->display[RECORD_DISPLAY_CLOCK].image,
                          (short)(seconds / 60) + RECORD_DIGIT_ANIMATION);
  short sec = seconds % 60;
  SetSpriteAnimationIndex(player->display[RECORD_DISPLAY_CLOCK + 1].image, sec / 10 + RECORD_DIGIT_ANIMATION);
  SetSpriteAnimationIndex(player->display[RECORD_DISPLAY_CLOCK + 2].image, sec % 10 + RECORD_DIGIT_ANIMATION);
  int t = player->timing.position;
  int length = (u8)player->record->song.pattern_count * MUSIC_PATTERN_TIME;
  player->display[RECORD_DISPLAY_KNOB].x =
      (((t / 256) * 256 / (length / 256)) * RECORD_POSITION_WIDTH) / 256 + RECORD_POSITION_LEFT;
}
