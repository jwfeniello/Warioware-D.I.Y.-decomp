#include "wwdiy/ashley_stage.h"

// The stage as it stands before a session (StartPlaySession): loads the
// palettes and sprite graphics of the session and places every sprite,
// most of them hidden.
extern "C" void AshleyStage_PrepareSession(AshleyStage *stage) {
  RemoveAshleyIntroSprites(stage);
  stage->shownMainBg2 = ASHLEY_NO_PICTURE;
  stage->shownSubBg2 = ASHLEY_NO_PICTURE;
  StopSoundEffect(stage->sound, 1);
  // Through volatile: the original does one after the other.
  gScreens[SCREEN_MAIN].layers |= SCREEN_LAYER_BG1;
  gScreens[SCREEN_SUB].layers |= SCREEN_LAYER_BG1;
  gScreens[SCREEN_MAIN].bgScroll[2][SCROLL_X] = 0;
  STAGE_SET_BRIGHTNESS(0);
  QueueObjCharData(&gOamSystem, GRAPHICS_MAIN_ENGINE, gAshleyMainSpriteTiles, 0, 1U);
  QueueObjCharData(&gOamSystem, GRAPHICS_SUB_ENGINE, gAshleySubSpriteTiles, 0, 1U);
  LoadPaletteFromBuffer(STAGE_PALETTE(TARGET_MAIN_BG), gAshleyBgPalette, 0);
  LoadPaletteFromBuffer(STAGE_PALETTE(TARGET_SUB_BG), gAshleyBgPalette, 0);
  LoadPaletteFromBuffer(STAGE_PALETTE(TARGET_MAIN_OBJ), gAshleySpritePalette, 0);
  LoadPaletteFromBuffer(STAGE_PALETTE(TARGET_SUB_OBJ), gAshleySpritePalette, 0);
  PaletteBuffer *mainPalette = STAGE_PALETTE(TARGET_MAIN_BG);
  *mainPalette->colors = 0;
  PaletteBuffer *subPalette = STAGE_PALETTE(TARGET_SUB_BG);
  *subPalette->colors = 0;
  for (int i = 0; i < STAGE_SCORE_DIGITS; i++) {
    SceneSprite *digit = &stage->scoreDigits[i];
    STAGE_USE_SPRITES(&stage->scoreDigits[i], stage->subSprites);
    stage->scoreDigits[i].target = SPRITE_TOP_SCREEN;
    SetSpriteAnimationIndex(digit->image, ASHLEY_SUB_DIGIT_0);
    SetStageSpritePosition_ov023(&stage->scoreDigits[i], gAshleyDigitX[i], gAshleyDigitY[i]);
  }
  for (int i = 0; i < STAGE_MAX_LIVES; i++) {
    SceneSprite *book = &stage->books[i];
    STAGE_USE_SPRITES(&stage->books[i], stage->subSprites);
    stage->books[i].target = SPRITE_TOP_SCREEN;
    SetSpriteAnimationIndex(book->image, ASHLEY_SUB_BOOK);
  }
  STAGE_USE_SPRITES(&stage->ashleyHead, stage->mainSprites);
  stage->ashleyHead.target = SPRITE_BOTTOM_SCREEN;
  STAGE_USE_SPRITES(&stage->red, stage->mainSprites);
  stage->red.target = SPRITE_BOTTOM_SCREEN;
  stage->red.x = ASHLEY_RED_X;
  stage->red.y = ASHLEY_RED_Y;
  SetSpriteAnimationIndex(stage->red.image, ASHLEY_MAIN_RED_GREY);
  for (int i = 0; i < 4; i++) {
    if (i == 3) {
      STAGE_USE_SPRITES(&stage->extras[i], stage->subSprites);
    } else {
      STAGE_USE_SPRITES(&stage->extras[i], stage->mainSprites);
    }
    stage->extras[i].target = SPRITE_BOTTOM_SCREEN;
    SetControlVisibility(&stage->extras[i], 0);
  }
  STAGE_USE_SPRITES(&stage->caption, stage->mainSprites);
  stage->caption.target = SPRITE_BOTTOM_SCREEN;
  SetControlVisibility(&stage->caption, 0);
  for (int i = 0; i < 3; i++) {
    STAGE_USE_SPRITES(&stage->captionTrail[i], stage->mainSprites);
    stage->captionTrail[i].target = SPRITE_BOTTOM_SCREEN;
    SetControlVisibility(&stage->captionTrail[i], 0);
  }
  for (int i = 0; i < ASHLEY_STARS; i++) {
    SceneSprite *star = &stage->stars[i];
    STAGE_USE_SPRITES(&stage->stars[i], stage->subSprites);
    stage->stars[i].target = SPRITE_TOP_SCREEN;
    SetSpriteAnimationIndex(star->image, ASHLEY_SUB_STAR);
    SetControlVisibility(&stage->stars[i], 0);
  }
  for (int i = 0; i < ASHLEY_STARS; i++)
    AddDisplayChild(&stage->play.stepList, &stage->stars[i]);
  for (int i = 0; i < STAGE_SCORE_DIGITS; i++)
    AddDisplayChild(&stage->play.stepList, &stage->scoreDigits[i]);
  for (int i = 0; i < STAGE_MAX_LIVES; i++)
    AddDisplayChild(&stage->play.stepList, &stage->books[i]);
  AddDisplayChild(&stage->play.stepList, &stage->ashleyHead);
  AddDisplayChild(&stage->play.stepList, &stage->red);
  for (int i = 0; i < 4; i++)
    AddDisplayChild(&stage->play.stepList, &stage->extras[i]);
  for (int i = 2; i >= 0; i--)
    AddDisplayChild(&stage->play.stepList, &stage->captionTrail[i]);
  AddDisplayChild(&stage->play.stepList, &stage->caption);
  STAGE_USE_SPRITES(&stage->name, stage->mainSprites);
  stage->name.target = SPRITE_BOTTOM_SCREEN;
  SetControlVisibility(&stage->name, 0);
  AddDisplayChild(&stage->play.stepList, &stage->name);
  STAGE_USE_SPRITES(&stage->boutiqueArms, stage->boutiqueSprites);
  stage->boutiqueArms.target = SPRITE_BOTTOM_SCREEN;
  SetControlVisibility(&stage->boutiqueArms, 0);
  STAGE_USE_SPRITES(&stage->mask, stage->boutiqueSprites);
  stage->mask.target = SPRITE_BOTTOM_SCREEN;
  SetControlVisibility(&stage->mask, 0);
  STAGE_USE_SPRITES(&stage->oldMask, stage->boutiqueSprites);
  stage->oldMask.target = SPRITE_BOTTOM_SCREEN;
  SetControlVisibility(&stage->oldMask, 0);
  STAGE_USE_SPRITES(&stage->boutiqueHands, stage->boutiqueSprites);
  stage->boutiqueHands.target = SPRITE_BOTTOM_SCREEN;
  SetControlVisibility(&stage->boutiqueHands, 0);
  STAGE_USE_SPRITES(&stage->boutiqueRed, stage->boutiqueSprites);
  stage->boutiqueRed.target = SPRITE_BOTTOM_SCREEN;
  SetControlVisibility(&stage->boutiqueRed, 0);
  AddDisplayChild(&stage->play.stepList, &stage->boutiqueArms);
  AddDisplayChild(&stage->play.stepList, &stage->mask);
  AddDisplayChild(&stage->play.stepList, &stage->oldMask);
  AddDisplayChild(&stage->play.stepList, &stage->boutiqueHands);
  AddDisplayChild(&stage->play.stepList, &stage->boutiqueRed);
  ShowAshleySceneryStep(stage, 0, gAshleyIdleScenery, ASHLEY_IDLE_SCENERY_STEPS);
  ShowAshleyFigureStep(stage, 0, gAshleyIdleFigure, ASHLEY_IDLE_FIGURE_STEPS);
}
