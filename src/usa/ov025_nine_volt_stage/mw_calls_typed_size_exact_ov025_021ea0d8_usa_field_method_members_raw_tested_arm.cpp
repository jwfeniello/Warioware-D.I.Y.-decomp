/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NineVoltStage_PrepareSession ov025_021ea0d8_usa_field_method_members_raw
#define AddDisplayChild target_02010eb0
#define SetSpriteAnimParams target_020118bc
#define SetSpriteAnimationIndex target_0200aa2c
#define GetPaletteIndexForTarget target_02007eb0
#define gPalettes target_021a0a6c
#define LoadPaletteFromBuffer target_02007b0c
#define SetTilemapFormatAndSize target_02008ddc
#define QueueObjCharData target_0200b1c0
#define SetControlVisibility target_0200ea20
#define UpdateSpriteImageMatrix target_0200a90c
#define gOamSystem target_021a0b70
#define gScreens target_020c94f4
#define gMainBg1 target_021a0ae4
#define gSubBg1 target_021a0b34
/* NAMES END */
#include "wwdiy/nine_volt_stage.h"

extern "C" {
int GetPaletteIndexForTarget(int target);
void LoadPaletteFromBuffer(PaletteBuffer *palette, unsigned char *data, int);
void SetTilemapFormatAndSize(BgLayer *layer, int tilemapSize, int);
void UpdateSpriteImageMatrix(SpriteImage *image);
void SetSpriteAnimationIndex(SpriteImage *image, short animation);
void QueueObjCharData(OamSystem *system, int target, unsigned char *chars, int offset, int compressed);
void SetControlVisibility(StageSprite *sprite, int visible);
/* Declared with a result: the original code depends on it. */
int AddDisplayChild(PlayList *list, StageSprite *sprite);
void SetSpriteAnimParams(StageSprite *sprite, int cells, int animations, int firstTile);
}

/* prepareSession (slot 46): the stage before the first round: graphics and
 * palettes of the sprites (the backdrops black), every sprite with its cells,
 * screen, first animation and place, all added to the scene's step list, and
 * BG1 as a 64-tile-wide layer for the street. */
extern "C" void NineVoltStage_PrepareSession(NineVoltStage *stage)
{
  PaletteBuffer *palette;

  QueueObjCharData(&gOamSystem, GRAPHICS_MAIN_ENGINE, gNineVoltMainObjChars, 0, 1);
  QueueObjCharData(&gOamSystem, GRAPHICS_SUB_ENGINE, gNineVoltSubObjChars, 0, 1);
  LoadPaletteFromBuffer(&gPalettes[GetPaletteIndexForTarget(STAGE_MAIN_BG)], gNineVoltStreetPalette, 0);
  LoadPaletteFromBuffer(&gPalettes[GetPaletteIndexForTarget(STAGE_SUB_BG)], gNineVoltStreetPalette, 0);
  LoadPaletteFromBuffer(&gPalettes[GetPaletteIndexForTarget(STAGE_MAIN_OBJ)], gNineVoltObjPalette, 0);
  LoadPaletteFromBuffer(&gPalettes[GetPaletteIndexForTarget(STAGE_SUB_OBJ)], gNineVoltObjPalette, 0);
  ((PaletteBuffer *)gPalettes)[GetPaletteIndexForTarget(STAGE_MAIN_BG)].colors[0] = 0;
  ((PaletteBuffer *)gPalettes)[GetPaletteIndexForTarget(STAGE_SUB_BG)].colors[0] = 0;
  for (int i = 0; i < NINE_VOLT_DIGITS; i++) {
    StageSprite *digit = &stage->scoreDigits[i];
    SetSpriteAnimParams(digit, stage->subSprites.cells, stage->subSprites.animations, 0);
    stage->scoreDigits[i].target = STAGE_SUB_OBJ;
    SetSpriteAnimationIndex(digit->image, NINE_VOLT_SUB_DIGIT);
    stage->scoreDigits[i].x = i * 16 + 112;
    stage->scoreDigits[i].y = 99;
  }
  SetSpriteAnimParams(&stage->livesLabel, stage->subSprites.cells, stage->subSprites.animations, 0);
  stage->livesLabel.target = STAGE_SUB_OBJ;
  SetSpriteAnimationIndex(stage->livesLabel.image, NINE_VOLT_SUB_LIVES + 4);
  SetSpriteAnimParams(&stage->nameLabel, stage->subSprites.cells, stage->subSprites.animations, 0);
  stage->nameLabel.target = STAGE_SUB_OBJ;
  SetSpriteAnimationIndex(stage->nameLabel.image, NINE_VOLT_SUB_NAME);
  stage->nameLabel.x = 48;
  stage->nameLabel.y = 20;
  SetSpriteAnimParams(&stage->livesIcon, stage->subSprites.cells, stage->subSprites.animations, 0);
  stage->livesIcon.target = STAGE_SUB_OBJ;
  SetSpriteAnimationIndex(stage->livesIcon.image, NINE_VOLT_SUB_HELMET);
  stage->livesIcon.x = 96;
  stage->livesIcon.y = 21;
  SetSpriteAnimParams(&stage->nineVolt, stage->mainSprites.cells, stage->mainSprites.animations, 0);
  stage->nineVolt.target = STAGE_MAIN_OBJ;
  SetSpriteAnimationIndex(stage->nineVolt.image, NINE_VOLT_ANIM_RIDE);
  stage->nineVolt.x = 0;
  stage->nineVolt.y = 0;
  SetSpriteAnimParams(&stage->block, stage->mainSprites.cells, stage->mainSprites.animations, 0);
  stage->block.target = STAGE_MAIN_OBJ;
  SetSpriteAnimationIndex(stage->block.image, NINE_VOLT_ANIM_BLOCK);
  stage->block.x = 124;
  stage->block.y = 64;
  SetSpriteAnimParams(&stage->coinMain, stage->mainSprites.cells, stage->mainSprites.animations, 0);
  stage->coinMain.target = STAGE_MAIN_OBJ;
  SetSpriteAnimParams(&stage->coinSub, stage->subSprites.cells, stage->subSprites.animations, 0);
  stage->coinSub.target = STAGE_SUB_OBJ;
  SetSpriteAnimParams(&stage->board, stage->mainSprites.cells, stage->mainSprites.animations, 0);
  stage->board.target = STAGE_MAIN_OBJ;
  SetSpriteAnimParams(&stage->eyes, stage->mainSprites.cells, stage->mainSprites.animations, 0);
  stage->eyes.target = STAGE_MAIN_OBJ;
  SetSpriteAnimParams(&stage->powerUp, stage->mainSprites.cells, stage->mainSprites.animations, 0);
  stage->powerUp.target = STAGE_MAIN_OBJ;
  SetSpriteAnimParams(&stage->message, stage->mainSprites.cells, stage->mainSprites.animations, 0);
  stage->message.target = STAGE_MAIN_OBJ;
  stage->message.image[0].affine = 1;
  UpdateSpriteImageMatrix(stage->message.image);
  SetSpriteAnimParams(&stage->goSign, stage->subSprites.cells, stage->subSprites.animations, 0);
  SetSpriteAnimationIndex(stage->goSign.image, NINE_VOLT_SUB_GO);
  stage->goSign.target = STAGE_SUB_OBJ;
  SetControlVisibility(&stage->goSign, 0);
  for (int i = 0; i < NINE_VOLT_CASTLE_SPRITES; i++) {
    SetSpriteAnimParams(&stage->castleSprites[i], stage->castle.cells, stage->castle.animations, 0);
    stage->castleSprites[i].target = STAGE_SUB_OBJ;
    SetControlVisibility(&stage->castleSprites[i], 0);
  }
  stage->castleSprites[NINE_VOLT_CASTLE_RIDER].target = STAGE_MAIN_OBJ;
  for (int i = 0; i < NINE_VOLT_DIGITS; i++) {
    AddDisplayChild(&stage->play.stepList, &stage->scoreDigits[i]);
  }
  AddDisplayChild(&stage->play.stepList, &stage->castleSprites[NINE_VOLT_CASTLE_FIREWORK]);
  AddDisplayChild(&stage->play.stepList, &stage->castleSprites[NINE_VOLT_CASTLE_FIREWORK + 1]);
  AddDisplayChild(&stage->play.stepList, &stage->castleSprites[NINE_VOLT_CASTLE_FIREWORK + 2]);
  AddDisplayChild(&stage->play.stepList, &stage->castleSprites[NINE_VOLT_CASTLE_FIREWORK + 3]);
  AddDisplayChild(&stage->play.stepList, &stage->castleSprites[NINE_VOLT_CASTLE_NAME]);
  AddDisplayChild(&stage->play.stepList, &stage->castleSprites[NINE_VOLT_CASTLE_ICON]);
  AddDisplayChild(&stage->play.stepList, &stage->castleSprites[NINE_VOLT_CASTLE_LIVES]);
  AddDisplayChild(&stage->play.stepList, &stage->livesLabel);
  AddDisplayChild(&stage->play.stepList, &stage->nameLabel);
  AddDisplayChild(&stage->play.stepList, &stage->livesIcon);
  AddDisplayChild(&stage->play.stepList, &stage->nineVolt);
  AddDisplayChild(&stage->play.stepList, &stage->board);
  AddDisplayChild(&stage->play.stepList, &stage->eyes);
  AddDisplayChild(&stage->play.stepList, &stage->coinMain);
  AddDisplayChild(&stage->play.stepList, &stage->coinSub);
  AddDisplayChild(&stage->play.stepList, &stage->block);
  AddDisplayChild(&stage->play.stepList, &stage->powerUp);
  AddDisplayChild(&stage->play.stepList, &stage->message);
  AddDisplayChild(&stage->play.stepList, &stage->goSign);
  AddDisplayChild(&stage->play.stepList, &stage->castleSprites[NINE_VOLT_CASTLE_FLAG]);
  AddDisplayChild(&stage->play.stepList, &stage->castleSprites[NINE_VOLT_CASTLE_RIDER]);
  gScreens[SCREEN_MAIN].bg1CharBase = 7;
  gScreens[SCREEN_SUB].bg1CharBase = 7;
  STAGE_BG_PRIORITY(SCREEN_MAIN, 1) = 1;
  STAGE_BG_PRIORITY(SCREEN_MAIN, 2) = 1;
  STAGE_BG_PRIORITY(SCREEN_SUB, 1) = 1;
  STAGE_BG_PRIORITY(SCREEN_SUB, 2) = 1;
  STAGE_BG1_SIZE(SCREEN_MAIN) = 1;
  SetTilemapFormatAndSize(&gMainBg1, TILEMAP_SIZE_64x32, 0);
  STAGE_BG1_SIZE(SCREEN_SUB) = 1;
  SetTilemapFormatAndSize(&gSubBg1, TILEMAP_SIZE_64x32, 0);
  stage->bossSky = 0;
  stage->fromCastle = 0;
}
