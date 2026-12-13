/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateMicrogameMaker ov012_021df970_usa_Function
#define SetEntryAnimation target_02011960
#define SetControlVisibility target_0200ea20
#define PlayMakerPreviewNote target_021e9bf4
#define PlayMakerPreviewDrum target_021e9cc0
#define StartAnimationSimple target_0200d730
#define QueueCanvasToVramDmaCopy target_01ff87fc
#define UpdateSceneLayerScroll target_02038cf0
#define SeekTempoTiming target_02034728
#define PositionSongPreviewCursor target_021e904c
#define InitTempoTiming target_020346e8
#define StopSongPreview target_021e2acc
#define SetSpriteAnimationIndex target_0200aa2c
#define UpdateAnimationTimer target_0200d814
#define UpdateScrollWithSpeedButton target_02038d04
#define ScrollBackgroundStep target_02038d8c
#define UpdatePromptPaletteCycle target_020378f8
#define GetSpriteTileNumber target_0200aa84
#define IncrementCounter target_02039d4c
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
#include "wwdiy/microgame_maker.h"
#include "wwdiy/music.h"
/* The scene control's virtual functions; slot 3 runs one frame. */
struct VObj { virtual void v0(); virtual void v1(); virtual void v2(s32); virtual void v3(s32); };

extern "C" {
void UpdateSceneLayerScroll(void *);
void SeekTempoTiming(void *, s32);
void PositionSongPreviewCursor(void *);
void InitTempoTiming(void *, int);
void StopSongPreview(void *, int);
void SetEntryAnimation(void *, int, int);
void SetControlVisibility(void *, int);
void PlayMakerPreviewNote(void *, int, int, int);
void PlayMakerPreviewDrum(void *, int, int);
void SetSpriteAnimationIndex(void *, int);
void UpdateAnimationTimer(void *);
void StartAnimationSimple(void *, int, int);
void UpdateScrollWithSpeedButton(void *);
void ScrollBackgroundStep(void *);
void UpdatePromptPaletteCycle(void *, int, s32);
int GetSpriteTileNumber(void *);
void QueueCanvasToVramDmaCopy(void *, int, u32, int, int);
void IncrementCounter(void *, int);

extern u8 *MAKER_GAME_SYMBOL;
}

/* The frame time: a word at +0x1C of the scene's virtual base, which the
 * vtable's word at -0xC locates. */
#define VBASE() ((u8 *)scene + *(s32 *)(*(u8 **)scene - 0xc))
#define FRAME_TIME() (*(s32 *)(VBASE() + 0x1c))
#define STEP scene->songTiming.step
#define PASS scene->songPass
/* Sound handles 11-14 play the four tracks, 15 the rhythm. */
#define TRACK_SOUND 0xb
#define DRUM_SOUND 0xf

/* The scene's frame update. On the music tab, while the preview plays: it
 * advances the song timing, moves the playhead, and at the end of the
 * pattern starts the second pass of a long game or stops. Every fourth
 * step flashes the bar mark of the pass; on each step with notes it plays
 * them (PlayMakerPreviewNote, PlayMakerPreviewDrum), shows a flash over
 * each note and bounces the playhead. Then, on every tab, it runs the
 * control's frame, scrolls the layers, cycles the prompt palette and
 * copies image2640 to sprite VRAM of both engines. */
extern "C" void UpdateMicrogameMaker(MicrogameMaker *scene) {
  u8 **gp = &MAKER_GAME_SYMBOL;
  int alt = (*gp)[MAKER_GAME_LENGTH] == MAKER_LENGTH_LONG ? 1 : 0;
  UpdateSceneLayerScroll(scene);
  if (scene->tabGroup.selected == MAKER_TAB_MUSIC) {
  switch (scene->songState) {
  case SONG_PLAYING: {
    SeekTempoTiming(&scene->songTiming, FRAME_TIME());
    PositionSongPreviewCursor(scene);
    if (scene->songTiming.stepReached == 0) {
      goto end;
    }
    if (STEP == MUSIC_STEPS) {
      InitTempoTiming(&scene->songTiming, 0);
      int n = ++PASS;
      if ((n == 1 && alt == 0) || (n == 2 && alt != 0)) {
        PASS = 0;
        StopSongPreview(scene, 0);
        goto end;
      }
    }
    {
      s32 v = STEP;
      if (v % MUSIC_STEPS_PER_BEAT == 0) {
        s32 beat = v / MUSIC_STEPS_PER_BEAT;
        if (beat >= 0 && beat < MUSIC_BEATS) {
          if (alt == 0 || PASS == 0) {
            SetEntryAnimation(&scene->barMarks[beat + 1], 0, 2);
          } else {
            SetEntryAnimation(&scene->secondBarMarks[beat + 1], 0, 2);
          }
        }
      }
    }
    if (STEP < 0) {
      goto end;
    }
    {
      int found = 0;
      int i;
      u8 *pattern = *gp + MAKER_GAME_PATTERN; /* MusicPattern */
      for (i = 0; i < SONG_TRACKS; i++) {
        SetControlVisibility(&scene->songWidgets[i + SONG_TRACK_FLASH], 0);
        int note = *(s8 *)(pattern + i * MUSIC_STEPS + STEP); /* notes[i][STEP] */
        if (note != MUSIC_NO_NOTE) {
          found = 1;
          PlayMakerPreviewNote(scene, i + TRACK_SOUND, i, note);
          scene->songWidgets[i + SONG_TRACK_FLASH].x = STEP * SONG_STEP_PIXELS + SONG_FLASH_X;
          SetControlVisibility(&scene->songWidgets[i + SONG_TRACK_FLASH], 1);
          SetEntryAnimation(&scene->songWidgets[i + SONG_TRACK_FLASH], 0, 0);
        }
      }
      SetControlVisibility(&scene->songWidgets[SONG_DRUM_FLASH], 0);
      for (i = 0; i < MUSIC_DRUM_ROWS; i++) {
        /* drums[i][STEP] */
        int drum = *(s8 *)(STEP + (pattern + i * MUSIC_STEPS) + MUSIC_PATTERN_DRUMS_OFFSET);
        if (drum != MUSIC_NO_NOTE) {
          found = 1;
          PlayMakerPreviewDrum(scene, DRUM_SOUND, drum);
          scene->songWidgets[SONG_DRUM_FLASH].x = STEP * SONG_STEP_PIXELS + SONG_FLASH_X;
          SetControlVisibility(&scene->songWidgets[SONG_DRUM_FLASH], 1);
          SetEntryAnimation(&scene->songWidgets[SONG_DRUM_FLASH], 0, 0);
        }
      }
      if (found) {
        SetSpriteAnimationIndex(scene->songWidgets[SONG_PLAYHEAD].image, SONG_PLAYHEAD_HIT);
        UpdateAnimationTimer(scene->songWidgets[SONG_PLAYHEAD].motion);
        StartAnimationSimple(scene->songWidgets[SONG_PLAYHEAD].motion, 0, -1);
        StartAnimationSimple(scene->songWidgets[SONG_PLAYHEAD].motion, 9, SONG_PLAYHEAD_PLAYING);
      }
    }
  }
  }
  }
end:
  {
    ((VObj *)&scene->base.control)->v3(FRAME_TIME());
  }
  UpdateScrollWithSpeedButton(scene);
  ScrollBackgroundStep(scene);
  UpdatePromptPaletteCycle(scene, 0x20, FRAME_TIME());
  int tile = GetSpriteTileNumber(scene->widgetsE1C4[0].image) << 7;
  /* The palette: bits 14-17 of the control's timer (+0x0C of the control,
   * scene + 0x44). */
  u32 pal = ((u32)scene->base.control.timer >> 14 & 0xf) << 10;
  QueueCanvasToVramDmaCopy(&scene->image2640, GRAPHICS_MAIN_ENGINE | GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ, pal, tile, 0x400);
  QueueCanvasToVramDmaCopy(&scene->image2640, GRAPHICS_MAIN_ENGINE | GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ, pal, tile + 0x400, 0x400);
  /* promptSprite + 0x170 (scene + 0x1DE94): probably whether the prompt
   * sprite is busy. */
  if (*(s32 *)&scene->promptSprite[0x170] == 0) {
    IncrementCounter(scene, 0);
  }
}
