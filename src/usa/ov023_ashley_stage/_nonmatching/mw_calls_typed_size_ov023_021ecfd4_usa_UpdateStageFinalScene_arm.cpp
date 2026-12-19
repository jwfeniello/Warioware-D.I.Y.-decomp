/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AshleyStage_IsSessionIntroDone ov023_021ecfd4_usa_UpdateStageFinalScene
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
#define gOamSystem target_021a0b70
#define SetSpriteAnimationIfChanged target_0200aa6c
#define LoadPaletteFile target_02007a58
#define QueueObjCharFile target_0200b0d8
#define ShowAshleyDemoStep target_021edba4
#define ShowAshleyWipeStep target_021edde4
#define StopSoundEffect target_02005bb0
#define PlaySoundIfEnabled target_02005b84
#define PlaySoundEffect target_02005ba4
#define SetRomDirectory target_0200136c
#define ShowAshleyFilmNoiseStep target_021ed9a8
#define LoadPaletteFromBuffer target_02007b0c
#define QueueObjCharData target_0200b1c0
#define ShowAshleySceneryStep target_021ed7c4
#define ShowAshleyFigureStep target_021ed69c
/* NAMES END */
#include "wwdiy/ashley_stage.h"

// Ticks at which the parts of the opening start and end.
#define CLOSE_START 16
#define CLOSE_FADE_OUT 350
#define SESSION_STAGE_START 358
#define SESSION_INTRO_END 376

// Every frame of the opening before a session, one tick a frame: the film
// crew's scene goes dark, then the close-up of the intro, in colour. Red
// tells Ashley off, a band wipes over the screens and the film goes on in
// grey: she bows her head and Red speaks, as in the intro. Then the stage.
// True when the session can start.
extern "C" int AshleyStage_IsSessionIntroDone(AshleyStage *stage, int time) {
  int phase;
  int elapsed;
  int ticks;
  int brightness;
  int i;

  ticks = STAGE_TICKS(time);
  brightness = 0;
  if ((stage->musicStarted == 0) && (ticks >= 16)) {
    StopSoundEffect(stage->play.music, 16);
    PlaySoundIfEnabled(stage->play.music, ASHLEY_MUSIC_SESSION);
    stage->musicStarted = 1U;
  }
  if ((stage->soundPlayed == 0) && (ticks >= 136)) {
    PlaySoundEffect(stage->sound, ASHLEY_SOUND_SESSION);
    stage->soundPlayed = 1U;
  }
  phase = stage->sessionIntroPhase;
  switch (phase) {
  case ASHLEY_SESSION_FADE:
    brightness = (0 - ticks) * 2;
    if (ticks >= 8) {
      stage->sessionIntroPhase = ASHLEY_SESSION_CLOSE;
      i = 0;
      do {
        SetControlVisibility(&stage->extras[i], 0);
        i += 1;
      } while (i < 4);
      SetControlVisibility(&stage->red, 0);
      SetControlVisibility(&stage->ashleyHead, 0);
      SetRomDirectory(gAshleyFolder);
      LoadPaletteFile(STAGE_PALETTE(TARGET_MAIN_OBJ), gAshleyDemoPaletteFile, 0);
      LoadPaletteFile(STAGE_PALETTE(TARGET_SUB_OBJ), gAshleyDemoPaletteFile, 0);
      QueueObjCharFile(&gOamSystem, GRAPHICS_MAIN_ENGINE, gAshleyDemoTilesFile, 0, 1U);
      QueueObjCharFile(&gOamSystem, GRAPHICS_SUB_ENGINE, gAshleyDemoTilesFile, 0, 1U);
      SetSpriteAnimationIndex(stage->demoAshley.image, ASHLEY_DEMO_DRESS_COLOR);
      stage->demoAshley.x = 87;
      stage->demoAshley.y = 55;
      SetControlVisibility(&stage->demoAshley, 1);
      SetSpriteAnimationIndex(stage->demoAshleyHead.image, ASHLEY_DEMO_HEAD_COLOR);
      stage->demoAshleyHead.x = 108;
      stage->demoAshleyHead.y = 148;
      SetControlVisibility(&stage->demoAshleyHead, 1);
      SetSpriteAnimationIndex(stage->demoAshleyEyes.image, ASHLEY_DEMO_EYE_COLOR);
      {
        short *place = &stage->demoAshleyEyes.x;
        place[0] = 64;
        place[1] = 147;
      }
      SetControlVisibility(&stage->demoAshleyEyes, 1);
      SetSpriteAnimationIndex(stage->demoRed.image, ASHLEY_DEMO_RED_COLOR);
      ((AshleyPlace *)&stage->demoRed.x)->x = 207;
      ((AshleyPlace *)&stage->demoRed.x)->y = 117;
      SetControlVisibility(&stage->demoRed, 1);
      STAGE_BOTTOM.priority[1] = 0;
      STAGE_TOP.priority[1] = 0;
      ShowAshleyDemoStep(stage, 0, gAshleySessionScenery, ASHLEY_SESSION_STEPS);
      ShowAshleyWipeStep(stage, 0, gAshleySessionWipe, ASHLEY_SESSION_WIPE_STEPS);
    }
    break;
  case ASHLEY_SESSION_CLOSE:
    if (ticks > CLOSE_FADE_OUT) {
      brightness = 0 - ((ticks - CLOSE_FADE_OUT) * 2);
    } else if (ticks <= 17) {
      brightness = ((ticks - 9) * 2) + STAGE_BLACK;
    } else {
      brightness = 0;
    }
    ShowAshleyDemoStep(stage, ticks - CLOSE_START, gAshleySessionScenery, ASHLEY_SESSION_STEPS);
    elapsed = ticks - CLOSE_START;
    if (elapsed <= 120) {
      ShowAshleyWipeStep(stage, elapsed, gAshleySessionWipe, ASHLEY_SESSION_WIPE_STEPS);
    } else {

      ShowAshleyFilmNoiseStep(stage, ticks % ASHLEY_NOISE_TICKS, gAshleyFilmNoise,
                              ASHLEY_NOISE_STEPS);
    }
    if (ticks > 274) {
      SetSpriteAnimationIfChanged(stage->demoRed.image, ASHLEY_DEMO_RED_TALKS);
    } else if (ticks > 209) {
      SetSpriteAnimationIfChanged(stage->demoAshley.image, ASHLEY_DEMO_DRESS_STEP);
      SetSpriteAnimationIfChanged(stage->demoAshleyHead.image, ASHLEY_DEMO_HEAD_BOWED);
    } else if (ticks > 129) {
      SetSpriteAnimationIndex(stage->demoAshley.image, ASHLEY_DEMO_DRESS);
      SetSpriteAnimationIndex(stage->demoAshleyHead.image, ASHLEY_DEMO_HEAD);
      SetControlVisibility(&stage->demoAshleyEyes, 0);
      SetSpriteAnimationIndex(stage->demoRed.image, ASHLEY_DEMO_RED);
    }
    if (ticks >= SESSION_STAGE_START) {
      SetControlVisibility(&stage->demoAshley, 0);
      SetControlVisibility(&stage->demoAshleyHead, 0);
      SetControlVisibility(&stage->demoRed, 0);
      LoadPaletteFromBuffer(STAGE_PALETTE(TARGET_MAIN_OBJ), gAshleySpritePalette, 0);
      QueueObjCharData(&gOamSystem, GRAPHICS_MAIN_ENGINE, gAshleyMainSpriteTiles, 0, 1U);
      stage->red.x = ASHLEY_RED_X;
      stage->red.y = ASHLEY_RED_Y;
      SetSpriteAnimationIndex(stage->red.image, ASHLEY_MAIN_RED_GREY);
      SetControlVisibility(&stage->red, 1);
      stage->sessionIntroPhase = ASHLEY_SESSION_STAGE;
    }
    break;
  case ASHLEY_SESSION_STAGE:
    if (ticks < 367) {
      brightness = ((ticks - 359) * 2) + STAGE_BLACK;
    } else {
      brightness = 0;
    }
    ShowAshleySceneryStep(stage, 0, gAshleyIdleScenery, ASHLEY_IDLE_SCENERY_STEPS);
    ShowAshleyFigureStep(stage, 0, gAshleyIdleFigure, ASHLEY_IDLE_FIGURE_STEPS);
    break;
  }
  if (brightness > 0) {
    brightness = 0;
  }
  if (brightness < STAGE_BLACK) {
    brightness = STAGE_BLACK;
  }
  STAGE_SET_BRIGHTNESS(brightness);
  if (ticks >= SESSION_INTRO_END) {
    return 1;
  }
  return 0;
}
