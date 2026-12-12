/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateArrangementPreviewPlayback ov018_021f3d84_usa_UpdateArrangementPreviewPlayback
#define ComputeMusicPlaybackPosition target_02034728
#define InitTempoTiming target_020346e8
#define StartAnimationSimple target_0200d730
#define gMusicSong target_021a2c1c
#define IsArrangementMode5 target_021f7928
#define SelectArrangementSlot target_021f6df4
#define PlayArrangementDrumPreview target_021f42e8
#define PlayChannelPatternPreview_021f41a4 target_021f41a4
#define SetSpriteAnimationIndex target_0200aa2c
#define UpdateAnimationTimer target_0200d814
#define GetCurrentSoundSelectionByte target_021f78a0
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/music.h"
extern "C" {
extern MusicSong *gMusicSong;
extern u8 target_021a2b75;
extern int target_021a2bf4; /* highlighted slot while in mode 5 */
extern int target_021a2bfc; /* probably the currently selected slot */
extern int target_021a2c0c;
int IsArrangementMode5(u8 *), GetCurrentSoundSelectionByte(u8 *);
void ComputeMusicPlaybackPosition(void *, int), InitTempoTiming(void *, int),
    SelectArrangementSlot(u8 *, int, int), PlayArrangementDrumPreview(u8 *, int, int, int),
    PlayChannelPatternPreview_021f41a4(u8 *, int, int, int, int), SetSpriteAnimationIndex(void *, short),
    UpdateAnimationTimer(void *), StartAnimationSimple(void *, int, int);
}
/* BPM of the song (60 + 10 * tempo index), 120 when there is none. */
static inline int bpm(u8 *editor) {
  int tempo = GetCurrentSoundSelectionByte(editor);
  return tempo == -1 ? 120 : tempo * 10 + 60;
}
/* An int read through a virtual base offset of the editor; passed to
 * ComputeMusicPlaybackPosition as the time that has passed. */
static inline int delta(u8 *editor) { return *(int *)(editor + (*(int **)editor)[-3] + 28); }
/* Editor fields by offset. */
#define I(off) (*(int *)(editor + (off)))
#define TIMING (editor + 0x1c5e4)  /* tempo timing state (InitTempoTiming) */
#define PLAY_STEP I(0x1c5f0)       /* song step: pattern * MUSIC_STEPS + step */
#define PLAY_TIME I(0x1c5f8)       /* 0xf0000 per pattern at 120 BPM */
#define STEP_REACHED editor[0x1c5fc] /* set when playback reached a new step */
#define CURRENT_TRACK I(0x209ec)   /* 0-3 melodic, 4 rhythm */

/* Advances the song preview in the arrangement view. Loops back to the start
 * at the end of the song (or within the highlighted slot in mode 5), follows
 * playback with the slot selection, and when a new step is reached plays its
 * notes: only the current track's while a track is being previewed,
 * otherwise all four melodic tracks and the rhythm hits. If anything played,
 * it flashes two sprites. */
extern "C" void UpdateArrangementPreviewPlayback(u8 *editor) {
  if (!I(0x1bd50))
    ComputeMusicPlaybackPosition(TIMING, delta(editor));
  int now = PLAY_TIME / bpm(editor) * 120;
  int b = bpm(editor);
  /* The (u8) casts match retail, which reads the count unsigned. */
  if (now >= (u8)gMusicSong->pattern_count * 0xf0000 / b * 120 && !IsArrangementMode5(editor)) {
    SelectArrangementSlot(editor, 0, 0);
    InitTempoTiming(TIMING, 0);
  }
  if (!STEP_REACHED)
    return;
  if (IsArrangementMode5(editor)) {
    int songStep = PLAY_STEP;
    if (songStep >= (target_021a2bf4 + 1) * MUSIC_STEPS || songStep < target_021a2bf4 * MUSIC_STEPS) {
      InitTempoTiming(TIMING, target_021a2bf4 * MUSIC_STEPS);
      ComputeMusicPlaybackPosition(TIMING, delta(editor));
    }
  } else if (PLAY_STEP >= (u8)gMusicSong->pattern_count * MUSIC_STEPS) {
    InitTempoTiming(TIMING, 0);
    ComputeMusicPlaybackPosition(TIMING, delta(editor));
  }
  int playing = PLAY_TIME / 0xf0000;
  if (!IsArrangementMode5(editor) && playing != target_021a2bfc)
    SelectArrangementSlot(editor, playing, 0);
  int songStep = PLAY_STEP, patternIndex = songStep / MUSIC_STEPS, step = songStep % MUSIC_STEPS;
  MusicPattern *pattern = &gMusicSong->patterns[patternIndex];
  int played = 0;
  if ((editor[0x1c5d0] && editor[0x1c5d2]) || target_021a2b75) {
    int track = CURRENT_TRACK;
    if (target_021a2b75)
      track = target_021a2c0c;
    if (track == 4) {
      for (int row = 0; row < MUSIC_DRUM_ROWS; ++row) {
        int drum = pattern->drums[row][step];
        if (drum != MUSIC_NO_NOTE) {
          PlayArrangementDrumPreview(editor, patternIndex, 15, drum);
          played = 1;
        }
      }
    } else {
      int note = pattern->notes[track][step];
      if (note != MUSIC_NO_NOTE) {
        PlayChannelPatternPreview_021f41a4(editor, patternIndex, track + 11, track, note);
        played = 1;
      }
    }
  } else {
    for (int track = 0; track < MUSIC_MELODIC_TRACKS; ++track) {
      int note = pattern->notes[track][step];
      if (note != MUSIC_NO_NOTE) {
        PlayChannelPatternPreview_021f41a4(editor, patternIndex, track + 11, track, note);
        played = 1;
      }
    }
    for (int row = 0; row < MUSIC_DRUM_ROWS; ++row) {
      int drum = pattern->drums[row][step];
      if (drum != MUSIC_NO_NOTE) {
        PlayArrangementDrumPreview(editor, patternIndex, 15, drum);
        played = 1;
      }
    }
  }
  if (played) {
    SetSpriteAnimationIndex(editor + 0xdadc, 144);
    UpdateAnimationTimer(editor + 0xda38);
    StartAnimationSimple(editor + 0xda38, 0, -1);
    StartAnimationSimple(editor + 0xda38, 9, 143);
    SetSpriteAnimationIndex(editor + 0xdc4c, 147);
    UpdateAnimationTimer(editor + 0xdba8);
    StartAnimationSimple(editor + 0xdba8, 0, -1);
    StartAnimationSimple(editor + 0xdba8, 9, 146);
    ComputeMusicPlaybackPosition(TIMING, 0);
  }
}
