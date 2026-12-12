/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateArrangementPreviewPlayback ov018_021f3d84_usa_UpdateArrangementPreviewPlayback
#define SeekTempoTiming target_02034728
#define StartAnimationSimple target_0200d730
#define gMusicSong target_021a2c1c
#define gArrangementHighlightedSlot target_021a2bf4
#define IsArrangementHighlighting target_021f7928
#define InitTempoTiming target_020346e8
#define SelectArrangementSlot target_021f6df4
#define PlayArrangementDrumPreview target_021f42e8
#define PlayChannelPatternPreview_021f41a4 target_021f41a4
#define SetSpriteAnimationIndex target_0200aa2c
#define UpdateAnimationTimer target_0200d814
#define gArrangementSelectedSlot target_021a2bfc
#define GetShownSongTempo target_021f78a0
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/music_editor.h"
extern "C" {
extern MusicSong *gMusicSong;
extern u8 target_021a2b75;  /* probably the track copy mode */
extern int gArrangementHighlightedSlot; /* highlighted slot in ARRANGE_HIGHLIGHTING */
extern int gArrangementSelectedSlot; /* selected slot */
extern int target_021a2c0c; /* track copied in that mode */
int IsArrangementHighlighting(ArrangementScene *), GetShownSongTempo(ArrangementScene *);
void SeekTempoTiming(MusicTiming *, int), InitTempoTiming(MusicTiming *, int),
    SelectArrangementSlot(ArrangementScene *, int, int),
    PlayArrangementDrumPreview(ArrangementScene *, int, int, int),
    PlayChannelPatternPreview_021f41a4(ArrangementScene *, int, int, int, int),
    SetSpriteAnimationIndex(u8 *, short), UpdateAnimationTimer(u8 *),
    StartAnimationSimple(u8 *, int, int);
}
/* BPM of the song (60 + 10 * tempo index), 120 when the index is -1. */
static inline int bpm(ArrangementScene *scene) {
  int tempo = GetShownSongTempo(scene);
  return tempo == -1 ? 120 : tempo * 10 + 60;
}
/* An int read through a virtual base offset of the scene (vtable[-3]);
 * passed to SeekTempoTiming, probably as the frame time. */
static inline int delta(ArrangementScene *scene) {
  u8 *base = (u8 *)scene;
  return *(int *)(base + (*(int **)base)[-3] + 28);
}

#define PREVIEW_PLAYER_MELODIC 11 /* sequence player of track t: 11 + t */
#define PREVIEW_PLAYER_DRUMS 15
#define ANIM_FLASH_LEFT 144  /* widgetsCE94[8], then 143 (playing) */
#define ANIM_FLASH_RIGHT 147 /* widgetsCE94[9], then 146 */

/* Advances song playback in the arrangement view (unless value1BD50 is
 * set). Loops back to the start at the end of the song, or within the
 * highlighted slot in ARRANGE_HIGHLIGHTING, follows playback with the
 * slot selection, and when a new step is reached plays its notes: only
 * the picker track's (gridFlags[0] and [2] set) or the copied track's
 * (track copy mode), otherwise all four melodic tracks and the rhythm
 * hits. If anything played, the playback button sprites (widgetsCE94[8]
 * and [9]) flash. */
extern "C" void UpdateArrangementPreviewPlayback(ArrangementScene *scene) {
  if (!scene->value1BD50)
    SeekTempoTiming(&scene->timing, delta(scene));
  int now = scene->timing.position / bpm(scene) * 120;
  int b = bpm(scene);
  /* The (u8) casts match retail, which reads the count unsigned. */
  if (now >= (u8)gMusicSong->pattern_count * MUSIC_PATTERN_TIME / b * 120 && !IsArrangementHighlighting(scene)) {
    SelectArrangementSlot(scene, 0, 0);
    InitTempoTiming(&scene->timing, 0);
  }
  /* timing.stepReached is read as a byte. */
  if (!*(u8 *)&scene->timing.stepReached)
    return;
  if (IsArrangementHighlighting(scene)) {
    int songStep = scene->timing.step;
    if (songStep >= (gArrangementHighlightedSlot + 1) * MUSIC_STEPS || songStep < gArrangementHighlightedSlot * MUSIC_STEPS) {
      InitTempoTiming(&scene->timing, gArrangementHighlightedSlot * MUSIC_STEPS);
      SeekTempoTiming(&scene->timing, delta(scene));
    }
  } else if (scene->timing.step >= (u8)gMusicSong->pattern_count * MUSIC_STEPS) {
    InitTempoTiming(&scene->timing, 0);
    SeekTempoTiming(&scene->timing, delta(scene));
  }
  int playing = scene->timing.position / MUSIC_PATTERN_TIME;
  if (!IsArrangementHighlighting(scene) && playing != gArrangementSelectedSlot)
    SelectArrangementSlot(scene, playing, 0);
  int songStep = scene->timing.step, patternIndex = songStep / MUSIC_STEPS, step = songStep % MUSIC_STEPS;
  MusicPattern *pattern = &gMusicSong->patterns[patternIndex];
  int played = 0;
  if ((scene->gridFlags[0] && scene->gridFlags[2]) || target_021a2b75) {
    int track = scene->pickerTrack;
    if (target_021a2b75)
      track = target_021a2c0c;
    if (track == MUSIC_RHYTHM_TRACK) {
      for (int row = 0; row < MUSIC_DRUM_ROWS; ++row) {
        int drum = pattern->drums[row][step];
        if (drum != MUSIC_NO_NOTE) {
          PlayArrangementDrumPreview(scene, patternIndex, PREVIEW_PLAYER_DRUMS, drum);
          played = 1;
        }
      }
    } else {
      int note = pattern->notes[track][step];
      if (note != MUSIC_NO_NOTE) {
        PlayChannelPatternPreview_021f41a4(scene, patternIndex, track + PREVIEW_PLAYER_MELODIC, track, note);
        played = 1;
      }
    }
  } else {
    for (int track = 0; track < MUSIC_MELODIC_TRACKS; ++track) {
      int note = pattern->notes[track][step];
      if (note != MUSIC_NO_NOTE) {
        PlayChannelPatternPreview_021f41a4(scene, patternIndex, track + PREVIEW_PLAYER_MELODIC, track, note);
        played = 1;
      }
    }
    for (int row = 0; row < MUSIC_DRUM_ROWS; ++row) {
      int drum = pattern->drums[row][step];
      if (drum != MUSIC_NO_NOTE) {
        PlayArrangementDrumPreview(scene, patternIndex, PREVIEW_PLAYER_DRUMS, drum);
        played = 1;
      }
    }
  }
  if (played) {
    SetSpriteAnimationIndex(scene->widgetsCE94[8].image, ANIM_FLASH_LEFT);
    UpdateAnimationTimer(scene->widgetsCE94[8].motion);
    StartAnimationSimple(scene->widgetsCE94[8].motion, 0, -1);
    StartAnimationSimple(scene->widgetsCE94[8].motion, 9, 143);
    SetSpriteAnimationIndex(scene->widgetsCE94[9].image, ANIM_FLASH_RIGHT);
    UpdateAnimationTimer(scene->widgetsCE94[9].motion);
    StartAnimationSimple(scene->widgetsCE94[9].motion, 0, -1);
    StartAnimationSimple(scene->widgetsCE94[9].motion, 9, 146);
    SeekTempoTiming(&scene->timing, 0);
  }
}
