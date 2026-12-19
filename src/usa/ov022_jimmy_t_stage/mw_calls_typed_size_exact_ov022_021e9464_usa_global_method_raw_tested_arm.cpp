/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define JimmyTStage_PrepareSession ov022_021e9464_usa_global_method_raw
#define SetSpriteAnimationIndex target_0200aa2c
#define AddDisplayChild target_02010eb0
#define SetSpriteAnimParams target_020118bc
#define LoadPaletteFromBuffer target_02007b0c
#define SetControlVisibility target_0200ea20
#define StopSoundEffect target_02005bb0
#define JimmyTStage_ReleaseIntroPictures target_021eb314
#define GetPaletteIndexForTarget target_02007eb0
#define gOamSystem target_021a0b70
#define JimmyTStage_ShowBottomFrame target_021eb180
#define JimmyTStage_ShowTopFrame target_021eb1f8
/* NAMES END */
#include "wwdiy/jimmy_t_stage.h"

extern "C" {
extern u8 gJimmyTPalette[], gJimmyTSpritePalette[];
extern u8 gJimmyTBottomSpriteChars[], gJimmyTTopSpriteChars[];
int GetPaletteIndexForTarget(...);
void LoadPaletteFromBuffer(...);
void StopSoundEffect(...);
void SetSpriteAnimationIndex(...);
void SetControlVisibility(...);
void AddDisplayChild(...);
void SetSpriteAnimParams(...);
void JimmyTStage_ReleaseIntroPictures(...);
}
/* The OAM system as a class: here the upload is called as a member, with
 * the names the build links it by. */
#define OamSystemObject Object_021a0b70
#define QueueObjCharData method_0200b1c0
struct OamSystemObject {
  void QueueObjCharData(int target, int file, int offset, int compressed);
};
#define gOamSystemObject (*(OamSystemObject *)&gOamSystem)

/* Hook prepareSession: frees the intro's pictures, loads the palettes and
 * the sprites' characters, and sets up every sprite of a session: the
 * score digits and life notes on the top screen, the sparkles, the afro,
 * the logo and the banner, all but the first two hidden. */
extern "C" void JimmyTStage_PrepareSession(JimmyTStage *stage)
{
  int i;

  JimmyTStage_ReleaseIntroPictures(stage);
  gStageDisplay.main.blendMode = DISPLAY_BLEND_BRIGHTNESS;
  gStageDisplay.main.blend[STAGE_BLEND_TOP_LAYERS] = STAGE_LAYER_BG1 | STAGE_LAYER_BG2 | STAGE_LAYER_OBJ;
  gStageDisplay.main.blend[STAGE_BLEND_BRIGHTNESS] = 0;
  gStageDisplay.sub.blendMode = DISPLAY_BLEND_BRIGHTNESS;
  gStageDisplay.sub.blend[STAGE_BLEND_TOP_LAYERS] = STAGE_LAYER_BG1 | STAGE_LAYER_BG2 | STAGE_LAYER_OBJ;
  gStageDisplay.sub.blend[STAGE_BLEND_BRIGHTNESS] = 0;
  gStageDisplay.main.priority[0] = 0;
  gStageDisplay.main.priority[2] = 1;
  gStageDisplay.sub.priority[0] = 0;
  gStageDisplay.sub.priority[2] = 1;
  gOamSystemObject.QueueObjCharData(GRAPHICS_MAIN_ENGINE, (int)gJimmyTBottomSpriteChars, 0, 1);
  gOamSystemObject.QueueObjCharData(GRAPHICS_SUB_ENGINE, (int)gJimmyTTopSpriteChars, 0, 1);
  LoadPaletteFromBuffer(STAGE_PALETTE(STAGE_BOTTOM_BG), gJimmyTPalette, 0);
  LoadPaletteFromBuffer(STAGE_PALETTE(STAGE_TOP_BG), gJimmyTPalette, 0);
  LoadPaletteFromBuffer(STAGE_PALETTE(STAGE_BOTTOM_OBJ), gJimmyTSpritePalette, 0);
  LoadPaletteFromBuffer(STAGE_PALETTE(STAGE_TOP_OBJ), gJimmyTSpritePalette, 0);
  /* Black backdrops: the green of colour 0 is the colour key of the zoom. */
  PaletteBuffer *palette;
  palette = STAGE_PALETTE(STAGE_BOTTOM_BG);
  palette->colors[PALETTE_BACKDROP] = 0;
  palette = STAGE_PALETTE(STAGE_TOP_BG);
  palette->colors[PALETTE_BACKDROP] = 0;
  for (i = 0; i < JIMMY_SCORE_DIGITS; i++) {
    StageSprite *digit = &stage->scoreDigits[i];
    SetSpriteAnimParams(digit, stage->topSprites.cells, stage->topSprites.animations, 0);
    stage->scoreDigits[i].target = STAGE_TOP_OBJ;
    SetSpriteAnimationIndex(&digit->image, JIMMY_SEQUENCE_DIGIT_0);
    stage->scoreDigits[i].x = i * 23 + 105;
    stage->scoreDigits[i].y = 40;
  }
  for (int j = 0; j < JIMMY_NOTES; j++) {
    StageSprite *note = &stage->lifeNotes[j];
    SetSpriteAnimParams(&stage->lifeNotes[j], stage->topSprites.cells, stage->topSprites.animations, 0);
    stage->lifeNotes[j].target = STAGE_TOP_OBJ;
    SetSpriteAnimationIndex(&note->image, JIMMY_SEQUENCE_NOTE);
  }
  for (i = 0; i < JIMMY_SPARKLES; i++) {
    SetSpriteAnimParams(&stage->sparkles[i], stage->bottomSprites.cells, stage->bottomSprites.animations, 0);
    SetControlVisibility(&stage->sparkles[i], 0);
  }
  SetSpriteAnimationIndex(&stage->sparkles[0].image, JIMMY_SEQUENCE_SPARKLE);
  stage->sparkles[0].target = STAGE_BOTTOM_OBJ;
  stage->sparkles[0].x = 50;
  stage->sparkles[0].y = 50;
  stage->sparkles[1].target = STAGE_BOTTOM_OBJ;
  SetSpriteAnimationIndex(&stage->sparkles[1].image, JIMMY_SEQUENCE_SPARKLE);
  stage->sparkles[1].x = 175;
  stage->sparkles[1].y = 120;
  SetSpriteAnimationIndex(&stage->sparkles[2].image, JIMMY_SEQUENCE_SPARKLE);
  stage->sparkles[2].target = STAGE_TOP_OBJ;
  stage->sparkles[2].x = 32;
  stage->sparkles[2].y = 40;
  SetSpriteAnimationIndex(&stage->sparkles[3].image, JIMMY_SEQUENCE_SPARKLE);
  stage->sparkles[3].target = STAGE_TOP_OBJ;
  stage->sparkles[3].x = 210;
  stage->sparkles[3].y = 165;
  SetSpriteAnimParams(&stage->hair, stage->topSprites.cells, stage->topSprites.animations, 0);
  stage->hair.target = STAGE_TOP_OBJ;
  SetSpriteAnimationIndex(&stage->hair.image, JIMMY_SEQUENCE_HAIR);
  SetControlVisibility(&stage->hair, 0);
  SetSpriteAnimParams(&stage->logo, stage->bottomSprites.cells, stage->bottomSprites.animations, 0);
  stage->logo.target = STAGE_BOTTOM_OBJ;
  SetSpriteAnimationIndex(&stage->logo.image, JIMMY_SEQUENCE_LOGO);
  SetControlVisibility(&stage->logo, 0);
  SetSpriteAnimParams(&stage->banner, stage->bottomSprites.cells, stage->bottomSprites.animations, 0);
  stage->banner.target = STAGE_BOTTOM_OBJ;
  SetControlVisibility(&stage->banner, 0);
  for (i = 0; i < JIMMY_SCORE_DIGITS; i++)
    AddDisplayChild(&stage->play.stepList, &stage->scoreDigits[i]);
  for (i = 0; i < JIMMY_NOTES; i++)
    AddDisplayChild(&stage->play.stepList, &stage->lifeNotes[i]);
  for (i = 0; i < JIMMY_SPARKLES; i++)
    AddDisplayChild(&stage->play.stepList, &stage->sparkles[i]);
  AddDisplayChild(&stage->play.stepList, &stage->hair);
  AddDisplayChild(&stage->play.stepList, &stage->logo);
  AddDisplayChild(&stage->play.stepList, &stage->banner);
  stage->leanLeft = 0;
  JimmyTStage_ShowBottomFrame(stage, JIMMY_STEP_BOTTOM + 2);
  JimmyTStage_ShowTopFrame(stage, JIMMY_STEP_TOP + 2, 1, 0);
  StopSoundEffect(stage->play.music, 1);
}
