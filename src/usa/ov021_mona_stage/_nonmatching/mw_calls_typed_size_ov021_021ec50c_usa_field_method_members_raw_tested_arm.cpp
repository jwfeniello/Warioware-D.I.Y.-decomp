/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MonaStage_SetUpSession ov021_021ec50c_usa_field_method_members_raw
#define SetSpriteAnimParams target_020118bc
#define SetSpriteAnimationIndex target_0200aa2c
#define AddDisplayChild target_02010eb0
#define GetPaletteIndexForTarget target_02007eb0
#define SetControlVisibility target_0200ea20
#define LoadCellBankFromMemory target_0200b2f4
#define LoadAnimationBankFromMemory target_0200b3cc
#define LoadPaletteFromBuffer target_02007b0c
#define LoadPaletteFromMemory target_02007bac
#define UpdateSpriteImageMatrix target_0200a90c
#define QueueObjCharData target_0200b1c0
#define FreeHeapLocked target_0200274c
#define StopSoundEffect target_02005bb0
#define LoadCharacterGraphicsMemory target_02008a28
#define gPalettes target_021a0a6c
#define gOamSystem target_021a0b70
/* NAMES END */
#include "wwdiy/mona_stage.h"

extern "C" {
int GetPaletteIndexForTarget(...);
void *LoadCellBankFromMemory(...);
void *LoadAnimationBankFromMemory(...);
unsigned int LoadPaletteFromBuffer(...);
unsigned int LoadPaletteFromMemory(...);
void FreeHeapLocked(...);
void StopSoundEffect(...);
void LoadCharacterGraphicsMemory(...);
void UpdateSpriteImageMatrix(...);
void SetSpriteAnimationIndex(...);
void QueueObjCharData(...);
void SetControlVisibility(...);
void AddDisplayChild(...);
void SetSpriteAnimParams(...);
extern u8 gMonaSpritePalette[], gMonaLightPalette[], gMonaLightChars[];
extern u8 gMonaBottomSpriteChars[], gMonaTopSpriteChars[];
extern u8 gMonaBottomCells[], gMonaBottomAnimations[], gMonaTopCells[], gMonaTopAnimations[];
extern u8 gMonaShopCells[], gMonaShopAnimations[];
}

/* SetControlVisibility, called as a member function of the sprite in four
 * places; the build links it by this name. */
struct Object_0200ea20 {
    void method_0200ea20(int visible);
};
#define HIDE(sprite) ((Object_0200ea20 *)&(sprite))->method_0200ea20(0)

/* Frees a bank file. The call has no argument: the file is still in r0
 * from the test. */
#define FREE_BANK_FILE(file) \
    if ((file) != 0) { \
        FreeHeapLocked(); \
        (file) = 0; \
    }
/* The compiler only produces the draft's code when the addresses are
 * integer sums: &gPalettes[index], &stage->member and, for the sprite
 * arrays, &stage->member[i] and its fields, by byte offset. */
#define PALETTE_AT(index) ((void *)((index) * sizeof(PaletteBuffer) + (unsigned int)gPalettes))
#define OAM_SYSTEM ((void *)(unsigned int)&gOamSystem)
#define MEMBER(member) ((void *)((int)stage + (int)&((MonaStage *)0)->member))
#define SPRITE_AT(member, offset) ((StageSprite *)((int)stage + (offset) + (int)&((MonaStage *)0)->member))
#define SPRITE(member, i) SPRITE_AT(member, (i) * (int)sizeof(StageSprite))
#define FIELD_AT(member, offset, field) \
    (*(short *)((int)stage + (offset) + (int)&((StageSprite *)&((MonaStage *)0)->member)->field))
#define SPRITE_FIELD(member, i, field) FIELD_AT(member, (i) * (int)sizeof(StageSprite), field)
/* image.affine = 1, as byte arithmetic. */
#define IMAGE_FLAGS(sprite) ((u8 *)(sprite))[0xC8 + 0x17]
#define SET_AFFINE(sprite) IMAGE_FLAGS(sprite) = IMAGE_FLAGS(sprite) & 0xFE | 1
#define SET_PRIORITY_1(sprite) \
    (sprite).image.attributes = (sprite).image.attributes & (0xFFFF & ~STAGE_SPRITE_PRIORITY_MASK) | STAGE_SPRITE_PRIORITY(1)

/* Sets a session up (called by prepareSession): turns the blended light
 * layer on, loads the palettes, the characters and the three sprite banks
 * from the overlay, and places every sprite: the score digits and torches
 * on the top screen, the sticks of the torches, the bats, the dark end of
 * the corridor, the banner, the logo and the shop's sprites on the bottom
 * one. The explorers and the temple's face go on the game over panel. */
extern "C" void MonaStage_SetUpSession(MonaStage *stage)
{
  int i;
  int offset;
  StageSprite *sprite;

  gStageDisplay.main.priority[1] = 0;
  gStageDisplay.sub.priority[1] = 0;
  gStageDisplay.main.bg01[1].charBase = 7;
  gStageDisplay.sub.bg01[1].charBase = 7;
  gStageDisplay.main.blend[STAGE_BLEND_TOP_LAYERS] = STAGE_LAYER_BG1;
  gStageDisplay.main.blend[STAGE_BLEND_BOTTOM_LAYERS] = STAGE_LAYER_BG2;
  gStageDisplay.main.blend[STAGE_BLEND_TOP_WEIGHT] = MONA_DARKNESS_MIN;
  gStageDisplay.main.blend[STAGE_BLEND_BOTTOM_WEIGHT] = 16 - MONA_DARKNESS_MIN;
  gStageDisplay.main.blendMode = DISPLAY_BLEND_ALPHA;
  gStageDisplay.sub.blend[STAGE_BLEND_TOP_LAYERS] = STAGE_LAYER_BG1;
  gStageDisplay.sub.blend[STAGE_BLEND_BOTTOM_LAYERS] = STAGE_LAYER_BG2;
  gStageDisplay.sub.blend[STAGE_BLEND_TOP_WEIGHT] = MONA_DARKNESS_MIN;
  gStageDisplay.sub.blend[STAGE_BLEND_BOTTOM_WEIGHT] = 16 - MONA_DARKNESS_MIN;
  gStageDisplay.sub.blendMode = DISPLAY_BLEND_ALPHA;
  i = GetPaletteIndexForTarget(STAGE_BOTTOM_OBJ);
  LoadPaletteFromBuffer(PALETTE_AT(i), (int)gMonaSpritePalette, 0);
  i = GetPaletteIndexForTarget(STAGE_TOP_OBJ);
  LoadPaletteFromBuffer(PALETTE_AT(i), (int)gMonaSpritePalette, 0);
  i = GetPaletteIndexForTarget(STAGE_BOTTOM_BG);
  LoadPaletteFromMemory(PALETTE_AT(i), (int)gMonaLightPalette, MONA_LIGHT_PALETTE_OFFSET, 0, MONA_LIGHT_PALETTE_BYTES);
  i = GetPaletteIndexForTarget(STAGE_TOP_BG);
  LoadPaletteFromMemory(PALETTE_AT(i), (int)gMonaLightPalette, MONA_LIGHT_PALETTE_OFFSET, 0, MONA_LIGHT_PALETTE_BYTES);
  QueueObjCharData(OAM_SYSTEM, GRAPHICS_MAIN_ENGINE, gMonaBottomSpriteChars, 0, 1);
  QueueObjCharData(OAM_SYSTEM, GRAPHICS_SUB_ENGINE, gMonaTopSpriteChars, 0, 1);
  LoadCharacterGraphicsMemory(STAGE_BOTH_BG | 1, (int)gMonaLightChars, 0, 1);
  FREE_BANK_FILE(stage->bottomBank.cellsFile)
  FREE_BANK_FILE(stage->bottomBank.animationsFile)
  stage->bottomBank.cellsFile = LoadCellBankFromMemory(&stage->bottomBank.cells, gMonaBottomCells, 0);
  stage->bottomBank.animationsFile = LoadAnimationBankFromMemory(&stage->bottomBank.animations, gMonaBottomAnimations, 0);
  FREE_BANK_FILE(stage->topBank.cellsFile)
  FREE_BANK_FILE(stage->topBank.animationsFile)
  stage->topBank.cellsFile = LoadCellBankFromMemory(&stage->topBank.cells, gMonaTopCells, 0);
  stage->topBank.animationsFile = LoadAnimationBankFromMemory(&stage->topBank.animations, gMonaTopAnimations, 0);
  gStageDisplay.main.priority[3] = 3;
  gStageDisplay.main.bg2.charBase = 2;
  gStageDisplay.sub.bg2.charBase = 2;
  i = 0;
  do {
    offset = i * sizeof(StageSprite);
    sprite = SPRITE_AT(scoreDigits, offset);
    SetSpriteAnimParams(sprite, stage->topBank.cells, stage->topBank.animations, 0);
    FIELD_AT(scoreDigits, offset, target) = STAGE_TOP_OBJ;
    SetSpriteAnimationIndex(&sprite->image, MONA_SEQUENCE_DIGIT_0);
    FIELD_AT(scoreDigits, offset, x) = (short)i * 23 + 106;
    i = i + 1;
    FIELD_AT(scoreDigits, offset, y) = 48;
  } while (i < MONA_SCORE_DIGITS);
  i = 0;
  do {
    sprite = SPRITE(torches, i);
    SetSpriteAnimParams(sprite, stage->topBank.cells, stage->topBank.animations, 0);
    SPRITE_FIELD(torches, i, target) = STAGE_TOP_OBJ;
    SetSpriteAnimationIndex(&sprite->image, MONA_SEQUENCE_TORCH);
    i = i + 1;
  } while (i < MONA_TORCHES);
  i = 0;
  do {
    sprite = SPRITE(fallingTorches, i);
    SetSpriteAnimParams(sprite, stage->bottomBank.cells, stage->bottomBank.animations, 0);
    SPRITE_FIELD(fallingTorches, i, target) = STAGE_BOTTOM_OBJ;
    SetSpriteAnimationIndex(&sprite->image, MONA_SEQUENCE_FALLING_TORCH);
    SET_AFFINE(sprite);
    UpdateSpriteImageMatrix(&sprite->image);
    i = i + 1;
  } while (i < MONA_TORCHES);
  i = 0;
  do {
    sprite = SPRITE(bats, i);
    SetSpriteAnimParams(sprite, stage->bottomBank.cells, stage->bottomBank.animations, 0);
    SPRITE_FIELD(bats, i, target) = STAGE_BOTTOM_OBJ;
    SetSpriteAnimationIndex(&sprite->image, MONA_SEQUENCE_BAT);
    SetControlVisibility(sprite, 0);
    SET_AFFINE(sprite);
    UpdateSpriteImageMatrix(&sprite->image);
    i = i + 1;
  } while (i < MONA_BATS);
  SetSpriteAnimParams(MEMBER(corridorEnd), stage->bottomBank.cells, stage->bottomBank.animations, 0);
  stage->corridorEnd.target = STAGE_BOTTOM_OBJ;
  SetSpriteAnimationIndex(&stage->corridorEnd.image, MONA_SEQUENCE_DARK_GROWS);
  stage->corridorEnd.x = 128;
  stage->corridorEnd.y = 70;
  HIDE(stage->corridorEnd);
  SET_PRIORITY_1(stage->corridorEnd);
  SetSpriteAnimParams(MEMBER(explorers), stage->bottomBank.cells, stage->bottomBank.animations, 0);
  stage->explorers.target = STAGE_BOTTOM_OBJ;
  SetSpriteAnimationIndex(&stage->explorers.image, MONA_SEQUENCE_WALK_OUT);
  stage->explorers.x = 128;
  stage->explorers.y = 77;
  SET_PRIORITY_1(stage->explorers);
  SetSpriteAnimParams(MEMBER(templeFace), stage->topBank.cells, stage->topBank.animations, 0);
  stage->templeFace.target = STAGE_TOP_OBJ;
  SetSpriteAnimationIndex(&stage->templeFace.image, MONA_SEQUENCE_TEMPLE_FACE);
  i = 0;
  stage->templeFace.x = 128;
  stage->templeFace.y = 85;
  do {
    SetControlVisibility(SPRITE(explorers, i), 0); /* and templeFace */
    i = i + 1;
  } while (i < 2);
  SetSpriteAnimParams(MEMBER(banner), stage->bottomBank.cells, stage->bottomBank.animations, 0);
  stage->banner.target = STAGE_BOTTOM_OBJ;
  SetSpriteAnimationIndex(&stage->banner.image, MONA_SEQUENCE_1UP);
  HIDE(stage->banner);
  i = 0;
  do {
    AddDisplayChild(MEMBER(play.stepList), SPRITE(scoreDigits, i));
    i = i + 1;
  } while (i < MONA_SCORE_DIGITS);
  i = 0;
  do {
    AddDisplayChild(MEMBER(play.stepList), SPRITE(torches, i));
    i = i + 1;
  } while (i < MONA_TORCHES);
  AddDisplayChild(MEMBER(play.stepList), MEMBER(corridorEnd));
  i = 0;
  do {
    AddDisplayChild(MEMBER(play.stepList), SPRITE(fallingTorches, i));
    i = i + 1;
  } while (i < MONA_TORCHES);
  AddDisplayChild(MEMBER(play.stepList), MEMBER(banner));
  i = 0;
  do {
    AddDisplayChild(MEMBER(play.stepList), SPRITE(bats, i));
    i = i + 1;
  } while (i < MONA_BATS);
  i = 0;
  do {
    AddDisplayChild(MEMBER(play.gameOverPanel), SPRITE(explorers, i)); /* and templeFace */
    i = i + 1;
  } while (i < 2);
  SetSpriteAnimParams(MEMBER(logo), stage->bottomBank.cells, stage->bottomBank.animations, 0);
  stage->logo.target = STAGE_BOTTOM_OBJ;
  SetSpriteAnimationIndex(&stage->logo.image, MONA_SEQUENCE_LOGO);
  HIDE(stage->logo);
  SET_PRIORITY_1(stage->logo);
  AddDisplayChild(MEMBER(play.stepList), MEMBER(logo));
  FREE_BANK_FILE(stage->shopBank.cellsFile)
  FREE_BANK_FILE(stage->shopBank.animationsFile)
  stage->shopBank.cellsFile = LoadCellBankFromMemory(&stage->shopBank.cells, gMonaShopCells, 0);
  stage->shopBank.animationsFile = LoadAnimationBankFromMemory(&stage->shopBank.animations, gMonaShopAnimations, 0);
  i = 0;
  do {
    SetSpriteAnimParams(SPRITE(shopSprites, i), stage->shopBank.cells, stage->shopBank.animations, 0);
    SPRITE_FIELD(shopSprites, i, target) = STAGE_BOTTOM_OBJ;
    SetControlVisibility(SPRITE(shopSprites, i), 0);
    i = i + 1;
  } while (i < MONA_SHOP_SPRITES);
  i = 0;
  do {
    AddDisplayChild(MEMBER(play.stepList), SPRITE(shopSprites, i));
    i = i + 1;
  } while (i < MONA_SHOP_SPRITES);
  StopSoundEffect(stage->sound, 0);
}
