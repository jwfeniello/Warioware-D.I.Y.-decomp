/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MonaStage_UpdateGameOver ov021_021eb548_usa_UpdateStageLayerTransition
#define SetControlVisibility target_0200ea20
#define MonaStage_SlideBannerOut target_021ece3c
#define LoadPaletteFile target_02007a58
#define QueueCanvasToVram target_01ff87cc
#define CopyTilemapRectangle target_0200906c
#define _s32_div_f target_020b3f68
#define SetRomDirectory target_0200136c
#define SetSpriteAnimationIndex target_0200aa2c
#define MonaStage_SetDarkness target_021ed220
#define MonaStage_SetBrightness target_021ed250
#define gPlayTempo target_020c0b70
#define gScreens target_020c94f4
#define GetPaletteIndexForTarget target_02007eb0
/* NAMES END */
#include "wwdiy/mona_stage.h"

extern "C" {
extern char gMonaDirectory[], gMonaFilmPaletteFile[];
int GetPaletteIndexForTarget(int);
void SetRomDirectory(char *), SetSpriteAnimationIndex(SpriteImage *, int),
    LoadPaletteFile(PaletteBuffer *, char *, int), MonaStage_SlideBannerOut(MonaStage *),
    MonaStage_SetDarkness(MonaStage *, int), MonaStage_SetBrightness(MonaStage *, int),
    SetControlVisibility(void *, int), QueueCanvasToVram(CanvasSurface *, int, int),
    CopyTilemapRectangle(BgLayer *, int, int, int, int, Tilemap *, int, int);
int _s32_div_f(int, int);
}

#define BANNER_TICKS 24            /* MonaStage_SlideBannerOut */
#define DARK_START 150             /* the light goes out */
#define OUTSIDE 171                /* the temple from outside */

/* The compiler only produces the retail code when the arguments of one of
 * the two palette loads pass through an inline function. */
template <class A0, class A1, class A2>
inline void loadPalette(const A0 &palette, A1 file, A2 offset) {
  LoadPaletteFile(palette, file, offset);
}

/* Hook updateGameOver: "GAME OVER" in the dark corridor; the banner leaves
 * by tick 150, when the last light goes out. From 171 on the temple is
 * seen from outside and fades in, its face angry, while the two explorers
 * come out of the gate and walk down out of the picture. */
extern "C" void MonaStage_UpdateGameOver(MonaStage *stage, int time) {
  short y;
  int tick;
  int i;
  int darkTicks;
  int outsideTicks;

  tick = STAGE_TICKS(time);
  if (tick < OUTSIDE) {
    if ((stage->bannerLeaving == 0) &&
        (tick >= DARK_START - _s32_div_f(BANNER_TICKS * PLAY_TEMPO_BASE, gPlayTempo))) {
      MonaStage_SlideBannerOut(stage);
    }
    if (tick > DARK_START) {
      darkTicks = tick - DARK_START;
      MonaStage_SetDarkness(stage, (darkTicks / 2) + MONA_DARKNESS_MIN);
    }
  } else {
    if (stage->leftTemple == 0) {
      SetControlVisibility(&stage->play.stepList, 0);
      gScreens[SCREEN_MAIN].layers &= ~STAGE_LAYER_BG1;
      gScreens[SCREEN_SUB].layers &= ~STAGE_LAYER_BG1;
      SetRomDirectory(gMonaDirectory);
      LoadPaletteFile(STAGE_PALETTE(STAGE_BOTTOM_BG), gMonaFilmPaletteFile, 0);
      loadPalette(STAGE_PALETTE(STAGE_TOP_BG), gMonaFilmPaletteFile, 0);
      QueueCanvasToVram(&stage->templeImage, STAGE_BOTTOM_BG | 2, 0);
      CopyTilemapRectangle(&gMainBg2, 0, 0, 32, 24, &stage->templeTilemap, 0, 25);
      QueueCanvasToVram(&stage->templeImage, STAGE_TOP_BG | 2, 0);
      CopyTilemapRectangle(&gSubBg2, 0, 0, 32, 24, &stage->templeTilemap, 0, 0);
      SetControlVisibility(&stage->templeFace, 1);
      SetSpriteAnimationIndex(&stage->explorers.image, MONA_SEQUENCE_WALK_OUT);
      /* volatile keeps the two stores apart, as in the retail code. */
      *(volatile short *)&stage->explorers.x = 128;
      *(volatile short *)&stage->explorers.y = 77;
      SetControlVisibility(&stage->explorers, 0);
      i = 0;
      do {
        SetControlVisibility(&stage->scoreDigits[i], 0);
        i += 1;
      } while (i < MONA_SCORE_DIGITS);
      SetControlVisibility(&stage->corridorEnd, 0);
      stage->leftTemple = 1U;
    }
    outsideTicks = tick - OUTSIDE;
    MonaStage_SetBrightness(stage, (outsideTicks / 2) + STAGE_BLACK);
    if (tick >= 16) { /* always true here */
      SetControlVisibility(&stage->explorers, 1);
      y = stage->explorers.y + 3;
      if ((int)y > 217) {
        y = 217;
      }
      stage->explorers.y = y;
    }
  }
  if ((stage->bannerLeaving == 0) &&
      (tick >= 240 - _s32_div_f(BANNER_TICKS * PLAY_TEMPO_BASE, gPlayTempo))) {
    MonaStage_SlideBannerOut(stage);
  }
}
