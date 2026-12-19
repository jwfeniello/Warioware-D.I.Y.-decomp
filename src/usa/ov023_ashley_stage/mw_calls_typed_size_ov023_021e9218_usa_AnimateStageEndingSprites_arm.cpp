/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AshleyStage_IsIntroDone ov023_021e9218_usa_AnimateStageEndingSprites
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIfChanged target_0200aa6c
#define SetSpriteAnimationIndex target_0200aa2c
#define LinearInterpolate target_0200c4b8
#define PlaySoundIfEnabled target_02005b84
#define LoadPaletteFromBuffer target_02007b0c
#define QueueObjCharData target_0200b1c0
#define ShowAshleyDemoStep target_021edba4
#define ShowAshleyFilmNoiseStep target_021ed9a8
#define ShowAshleySceneryStep target_021ed7c4
#define ShowAshleyFigureStep target_021ed69c
#define InterpolateQuadratic target_0200c4e8
#define InterpolateQuadraticOut target_0200c558
#define GetPaletteIndexForTarget target_02007eb0
#define gOamSystem target_021a0b70
/* NAMES END */
#define STAGE_OWN_PROTOTYPES
#include "wwdiy/ashley_stage.h"

extern "C" {
void PlaySoundIfEnabled(void *, int), SetSpriteAnimationIfChanged(void *, int),
    SetSpriteAnimationIndex(void *, int), SetControlVisibility(void *, int),
    LoadPaletteFromBuffer(PaletteBuffer *, void *, int),
    QueueObjCharData(OamSystem *, int, void *, int, int),
    ShowAshleyDemoStep(AshleyStage *, int, AshleyStep *, int),
    ShowAshleyFilmNoiseStep(AshleyStage *, int, AshleyStep *, int),
    ShowAshleySceneryStep(AshleyStage *, int, AshleyStep *, int),
    ShowAshleyFigureStep(AshleyStage *, int, AshleyStep *, int);
int GetPaletteIndexForTarget(int), LinearInterpolate(int, int, int, int, int),
    InterpolateQuadratic(int, int, int, int, int),
    InterpolateQuadraticOut(int, int, int, int, int);
}

// Ticks at which the phases of the intro end.
#define LEADER_END 121
#define TITLE_END 570
#define PATH_END 721
#define CLOSE_END 1062
#define INTRO_END 1080
// The title's picture, two screens wide, moves from the mansion to Ashley.
#define TITLE_PAN_START 250
#define TITLE_PAN_MIDDLE 334
#define TITLE_PAN_END 417

// Every frame of the intro, at one tick a frame: the film leader counts 3,
// 2, 1; the title; Ashley and Red on the path; both close up, where Ashley
// bows her head and Red speaks; then the stage. Each phase fades in from
// black and out again. True when the session can start.
extern "C" int AshleyStage_IsIntroDone(AshleyStage *stage, int time) {
  int ticks;
  int brightness;
  unsigned int phase;
  unsigned int nextPhase;

  ticks = STAGE_TICKS(time);
  brightness = 0;
  if ((stage->musicStarted == 0) && (ticks >= 841)) {
    PlaySoundIfEnabled(stage->play.music, ASHLEY_MUSIC_INTRO_END);
    stage->musicStarted = 1U;
  }
  phase = *(unsigned int *)&stage->introPhase;
  switch (phase) {
  default:
    break;
  case ASHLEY_INTRO_LEADER:
    if (ticks > 80) {
      SetSpriteAnimationIfChanged(stage->countdownDigit.image, ASHLEY_DEMO_ONE);
    } else if (ticks > 40) {
      SetSpriteAnimationIfChanged(stage->countdownDigit.image, ASHLEY_DEMO_TWO);
    }
    break;
  case ASHLEY_INTRO_TITLE:
    if (ticks >= 561) {
      brightness = LinearInterpolate(ticks, 561, TITLE_END, 0, STAGE_BLACK);
    } else {
      brightness = 0;
      if (ticks <= 142) {
        brightness = LinearInterpolate(ticks, 122, 142, STAGE_BLACK, 0);
      }
    }
    if ((ticks >= TITLE_PAN_START) && (ticks <= TITLE_PAN_MIDDLE)) {
      STAGE_BOTTOM.scroll[2][SCROLL_X] =
          InterpolateQuadratic(ticks, TITLE_PAN_START, TITLE_PAN_MIDDLE, 0, 128);
    }
    if ((ticks >= TITLE_PAN_MIDDLE + 1) && (ticks <= TITLE_PAN_END)) {
      STAGE_BOTTOM.scroll[2][SCROLL_X] =
          InterpolateQuadraticOut(ticks, TITLE_PAN_MIDDLE + 1, TITLE_PAN_END, 128, 256);
    }
    stage->demoAshley.x = (short)(427 - STAGE_BOTTOM.scroll[2][SCROLL_X]);
    stage->demoAshleyEyes.x = (short)(424 - STAGE_BOTTOM.scroll[2][SCROLL_X]);
    if (ticks >= 470) {
      SetSpriteAnimationIfChanged(stage->demoAshleyEyes.image, ASHLEY_DEMO_BLINK);
      SetControlVisibility(&stage->demoAshleyEyes, 1);
    }
    break;
  case ASHLEY_INTRO_PATH:
    brightness = 0;
    if (ticks <= 580) {
      brightness = LinearInterpolate(ticks, TITLE_END, 580, STAGE_BLACK, 0);
    }
    break;
  case ASHLEY_INTRO_CLOSE:
    if (ticks >= 914) {
      SetSpriteAnimationIfChanged(stage->demoAshley.image, ASHLEY_DEMO_DRESS_STEP);
      SetSpriteAnimationIfChanged(stage->demoAshleyHead.image, ASHLEY_DEMO_HEAD_BOWED);
    }
    if (ticks >= 979) {
      SetSpriteAnimationIfChanged(stage->demoRed.image, ASHLEY_DEMO_RED_TALKS);
    }
    if (ticks >= 1046) {
      brightness = LinearInterpolate(ticks, 1046, 1058, 0, STAGE_BLACK);
    }
    break;
  case ASHLEY_INTRO_STAGE:
    if (ticks <= 1072) {
      brightness = LinearInterpolate(ticks, CLOSE_END, 1072, STAGE_BLACK, 0);
    }
    break;
  }
  // On to the next phase.
  nextPhase = *(unsigned int *)&stage->introPhase;
  switch (nextPhase) {
  case ASHLEY_INTRO_STAGE:
    break;
  case ASHLEY_INTRO_LEADER:
    if (ticks > LEADER_END) {
      SetControlVisibility(&stage->countdownDigit, 0);
      SetSpriteAnimationIndex(stage->demoAshley.image, ASHLEY_DEMO_PORTRAIT);
      stage->demoAshley.x = 427;
      stage->demoAshley.y = 87;
      SetControlVisibility(&stage->demoAshley, 1);
      {
        // volatile: the original stores these two in this order.
        *(volatile short *)&stage->demoAshleyEyes.x = 424;
        *(volatile short *)&stage->demoAshleyEyes.y = 110;
      }
      brightness = STAGE_BLACK;
      *(unsigned int *)&stage->introPhase = ASHLEY_INTRO_TITLE;
    }
    break;
  case ASHLEY_INTRO_TITLE:
    if (ticks > TITLE_END) {
      STAGE_BOTTOM.scroll[2][SCROLL_X] = 0;
      SetSpriteAnimationIndex(stage->demoAshley.image, ASHLEY_DEMO_SMALL);
      stage->demoAshley.x = 79;
      stage->demoAshley.y = 98;
      SetControlVisibility(&stage->demoAshley, 1);
      SetControlVisibility(&stage->demoAshleyEyes, 0);
      *(unsigned int *)&stage->introPhase = ASHLEY_INTRO_PATH;
    }
    break;
  case ASHLEY_INTRO_PATH:
    if (ticks > PATH_END) {
      SetSpriteAnimationIndex(stage->demoAshley.image, ASHLEY_DEMO_DRESS);
      stage->demoAshley.x = 87;
      stage->demoAshley.y = 55;
      SetControlVisibility(&stage->demoAshley, 1);
      SetSpriteAnimationIndex(stage->demoRed.image, ASHLEY_DEMO_RED);
      stage->demoRed.x = 207;
      stage->demoRed.y = 117;
      SetControlVisibility(&stage->demoRed, 1);
      SetSpriteAnimationIndex(stage->demoAshleyHead.image, ASHLEY_DEMO_HEAD);
      stage->demoAshleyHead.x = 108;
      stage->demoAshleyHead.y = 148;
      SetControlVisibility(&stage->demoAshleyHead, 1);
      *(unsigned int *)&stage->introPhase = ASHLEY_INTRO_CLOSE;
    }
    break;
  case ASHLEY_INTRO_CLOSE:
    if (ticks > CLOSE_END) {
      SetControlVisibility(&stage->demoAshley, 0);
      SetControlVisibility(&stage->demoAshleyHead, 0);
      SetControlVisibility(&stage->demoRed, 0);
      LoadPaletteFromBuffer(STAGE_PALETTE(TARGET_MAIN_OBJ), gAshleySpritePalette, 0);
      QueueObjCharData(&gOamSystem, GRAPHICS_MAIN_ENGINE, gAshleyMainSpriteTiles, 0, 1U);
      SetControlVisibility(&stage->red, 1);
      stage->shownMainBg2 = ASHLEY_NO_PICTURE;
      stage->shownSubBg2 = ASHLEY_NO_PICTURE;
      *(unsigned int *)&stage->introPhase = ASHLEY_INTRO_STAGE;
    }
    break;
  }
  if (*(unsigned int *)&stage->introPhase != ASHLEY_INTRO_STAGE) {
    ShowAshleyDemoStep(stage, ticks, gAshleyIntroScenery, ASHLEY_INTRO_STEPS);

    ShowAshleyFilmNoiseStep(stage, (ticks % ASHLEY_NOISE_TICKS), gAshleyFilmNoise,
                            ASHLEY_NOISE_STEPS);
  } else {
    ShowAshleySceneryStep(stage, 0, gAshleyIdleScenery, ASHLEY_IDLE_SCENERY_STEPS);
    ShowAshleyFigureStep(stage, 0, gAshleyIdleFigure, ASHLEY_IDLE_FIGURE_STEPS);
  }
  if (brightness > 0) {
    brightness = 0;
  }
  if (brightness < STAGE_BLACK) {
    brightness = STAGE_BLACK;
  }
  STAGE_SET_BRIGHTNESS(brightness);
  if (ticks > INTRO_END) {
    return 1;
  }
  return 0;
}
