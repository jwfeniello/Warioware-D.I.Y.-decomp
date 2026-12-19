/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AshleyStage_StartIntro ov023_021e8e30_usa_InitializeStageSceneWidgets
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define AddDisplayChild target_02010eb0
#define LoadPaletteFile target_02007a58
#define QueueObjCharFile target_0200b0d8
#define gOamSystem target_021a0b70
#define SetRomDirectory target_0200136c
#define SetTilemapFormatAndSize target_02008ddc
#define ShowAshleyDemoStep target_021edba4
#define ShowAshleyFilmNoiseStep target_021ed9a8
#define PlaySoundIfEnabled target_02005b84
#define PlaySoundEffect target_02005ba4
/* NAMES END */
#include "wwdiy/ashley_stage.h"

// Starts the cartoon before the session (StartPlayIntro): a film leader
// counts down, then the title "Magical Witch Ashley". Sets up the screens,
// loads the sprite graphics of the intro and places its sprites;
// AshleyStage_IsIntroDone plays it.
extern "C" void AshleyStage_StartIntro(AshleyStage *stage) {
  SetRomDirectory(gAshleyFolder);
  STAGE_BOTTOM.bg01[1].charBase = 7;
  STAGE_TOP.bg01[1].charBase = 7;
  STAGE_BOTTOM.bg2.charBase = 6;
  STAGE_TOP.bg2.charBase = 6;
  STAGE_BOTTOM.layers = STAGE_LAYERS | SCREEN_LAYER_BG0;
  STAGE_TOP.layers = STAGE_LAYERS | SCREEN_LAYER_BG0;
  STAGE_BOTTOM.priority[0] = 0;
  STAGE_BOTTOM.priority[1] = 0;
  STAGE_BOTTOM.priority[2] = 1;
  STAGE_TOP.priority[0] = 0;
  STAGE_TOP.priority[1] = 0;
  STAGE_TOP.priority[2] = 1;
  // The picture of the title is two screens wide.
  STAGE_BOTTOM.bg2.textSize = BG_SIZE_WIDE;
  SetTilemapFormatAndSize(&gMainBg2, TILEMAP_SIZE_64x32, TILEMAP_TEXT);
  ShowAshleyDemoStep(stage, 0, gAshleyIntroScenery, ASHLEY_INTRO_STEPS);
  ShowAshleyFilmNoiseStep(stage, 0, gAshleyFilmNoise, ASHLEY_NOISE_STEPS);
  LoadPaletteFile(STAGE_PALETTE(TARGET_MAIN_OBJ), gAshleyDemoPaletteFile, 0);
  LoadPaletteFile(STAGE_PALETTE(TARGET_SUB_OBJ), gAshleyDemoPaletteFile, 0);
  QueueObjCharFile(&gOamSystem, GRAPHICS_MAIN_ENGINE, gAshleyDemoTilesFile, 0, 1U);
  QueueObjCharFile(&gOamSystem, GRAPHICS_SUB_ENGINE, gAshleyDemoTilesFile, 0, 1U);
  STAGE_USE_SPRITES(&stage->countdownDigit, stage->demoSprites);
  stage->countdownDigit.target = SPRITE_BOTTOM_SCREEN;
  SetSpriteAnimationIndex(stage->countdownDigit.image, ASHLEY_DEMO_THREE);
  stage->countdownDigit.x = 128;
  stage->countdownDigit.y = 81;
  SetControlVisibility(&stage->countdownDigit, 1);
  STAGE_USE_SPRITES(&stage->demoAshley, stage->demoSprites);
  stage->demoAshley.target = SPRITE_BOTTOM_SCREEN;
  SetSpriteAnimationIndex(stage->demoAshley.image, ASHLEY_DEMO_NONE);
  SetControlVisibility(&stage->demoAshley, 0);
  STAGE_USE_SPRITES(&stage->demoAshleyHead, stage->demoSprites);
  stage->demoAshleyHead.target = SPRITE_TOP_SCREEN;
  SetSpriteAnimationIndex(stage->demoAshleyHead.image, ASHLEY_DEMO_NONE);
  SetControlVisibility(&stage->demoAshleyHead, 0);
  STAGE_USE_SPRITES(&stage->demoAshleyEyes, stage->demoSprites);
  stage->demoAshleyEyes.target = SPRITE_BOTTOM_SCREEN;
  SetSpriteAnimationIndex(stage->demoAshleyEyes.image, ASHLEY_DEMO_NONE);
  SetControlVisibility(&stage->demoAshleyEyes, 0);
  STAGE_USE_SPRITES(&stage->demoRed, stage->demoSprites);
  stage->demoRed.target = SPRITE_BOTTOM_SCREEN;
  SetSpriteAnimationIndex(stage->demoRed.image, ASHLEY_DEMO_NONE);
  SetControlVisibility(&stage->demoRed, 0);
  STAGE_USE_SPRITES(&stage->red, stage->mainSprites);
  stage->red.target = SPRITE_BOTTOM_SCREEN;
  stage->red.x = ASHLEY_RED_X;
  stage->red.y = ASHLEY_RED_Y;
  SetSpriteAnimationIndex(stage->red.image, ASHLEY_MAIN_RED_GREY);
  SetControlVisibility(&stage->red, 0);
  AddDisplayChild(&stage->play.stepList, &stage->countdownDigit);
  AddDisplayChild(&stage->play.stepList, &stage->demoAshley);
  AddDisplayChild(&stage->play.stepList, &stage->demoAshleyHead);
  AddDisplayChild(&stage->play.stepList, &stage->demoAshleyEyes);
  AddDisplayChild(&stage->play.stepList, &stage->demoRed);
  AddDisplayChild(&stage->play.stepList, &stage->red);
  stage->introPhase = ASHLEY_INTRO_LEADER;
  stage->musicStarted = 0;
  PlaySoundIfEnabled(stage->play.music, ASHLEY_MUSIC_INTRO);
  PlaySoundEffect(stage->sound, ASHLEY_SOUND_INTRO);
}
