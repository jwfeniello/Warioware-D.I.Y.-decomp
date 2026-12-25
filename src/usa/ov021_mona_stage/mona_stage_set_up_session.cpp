#include "wwdiy/mona_stage.h"

extern "C" {
int GetPaletteIndexForTarget(int target);
/* The results of these two and of AddDisplayChild are not used; with void
 * the compiler puts the code together differently. */
int LoadPaletteFromBuffer(PaletteBuffer *, u8 *, int);
int LoadPaletteFromMemory(PaletteBuffer *, u8 *, int, int, int);
void QueueObjCharData(OamSystem *, int engine, u8 *, int, int);
void LoadCharacterGraphicsMemory(int target, u8 *, int, int);
void FreeHeapLocked(void *);
void *LoadCellBankFromMemory(int *cells, u8 *data, int);
void *LoadAnimationBankFromMemory(int *animations, u8 *data, int);
void SetSpriteAnimParams(StageSprite *, int cells, int animations, int);
void SetSpriteAnimationIndex(SpriteImage *, short);
void UpdateSpriteImageMatrix(SpriteImage *);
void SetControlVisibility(StageSprite *, int);
int AddDisplayChild(void *list, StageSprite *);
void StopSoundEffect(u8 *, int);
extern u8 gMonaSpritePalette[], gMonaLightPalette[], gMonaLightChars[];
extern u8 gMonaBottomSpriteChars[], gMonaTopSpriteChars[];
extern u8 gMonaBottomCells[], gMonaBottomAnimations[], gMonaTopCells[], gMonaTopAnimations[];
extern u8 gMonaShopCells[], gMonaShopAnimations[];
}

/* OAM attribute 2. */
struct SpriteAttributes {
    u16 tile : 10;
    u16 priority : 2;
    u16 palette : 4;
};
#define SET_PRIORITY(sprite, n) (((SpriteAttributes *)&(sprite).image.attributes)->priority = (n))

static inline PaletteBuffer *PaletteAt(int index) {
    return &gPalettes[index];
}
#define PALETTE_FOR(target) PaletteAt(GetPaletteIndexForTarget(target))

#define USE_BANK(sprite, bank) SetSpriteAnimParams(sprite, (bank).cells, (bank).animations, 0)

/* Replaces the files of a sprite bank by others from the overlay. */
#define LOAD_BANK(bank, cellsData, animationsData)                                               \
    do {                                                                                         \
        if ((bank).cellsFile != 0) {                                                             \
            FreeHeapLocked((bank).cellsFile);                                                    \
            (bank).cellsFile = 0;                                                                \
        }                                                                                        \
        if ((bank).animationsFile != 0) {                                                        \
            FreeHeapLocked((bank).animationsFile);                                               \
            (bank).animationsFile = 0;                                                           \
        }                                                                                        \
        (bank).cellsFile = LoadCellBankFromMemory(&(bank).cells, cellsData, 0);                  \
        (bank).animationsFile = LoadAnimationBankFromMemory(&(bank).animations, animationsData, 0); \
    } while (0)

/* Sets a session up (called by prepareSession): turns the blended light
 * layer on, loads the palettes, the characters and the three sprite banks
 * from the overlay, and places every sprite: the score digits and torches
 * on the top screen, the sticks of the torches, the bats, the dark end of
 * the corridor, the banner, the logo and the shop's sprites on the bottom
 * one. The explorers and the temple's face go on the game over panel. */
extern "C" void MonaStage_SetUpSession(MonaStage *stage)
{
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
    LoadPaletteFromBuffer(PALETTE_FOR(STAGE_BOTTOM_OBJ), gMonaSpritePalette, 0);
    LoadPaletteFromBuffer(PALETTE_FOR(STAGE_TOP_OBJ), gMonaSpritePalette, 0);
    LoadPaletteFromMemory(PALETTE_FOR(STAGE_BOTTOM_BG), gMonaLightPalette, MONA_LIGHT_PALETTE_OFFSET, 0,
                          MONA_LIGHT_PALETTE_BYTES);
    LoadPaletteFromMemory(PALETTE_FOR(STAGE_TOP_BG), gMonaLightPalette, MONA_LIGHT_PALETTE_OFFSET, 0,
                          MONA_LIGHT_PALETTE_BYTES);
    QueueObjCharData(&gOamSystem, GRAPHICS_MAIN_ENGINE, gMonaBottomSpriteChars, 0, 1);
    QueueObjCharData(&gOamSystem, GRAPHICS_SUB_ENGINE, gMonaTopSpriteChars, 0, 1);
    LoadCharacterGraphicsMemory(STAGE_BOTH_BG | 1, gMonaLightChars, 0, 1);
    LOAD_BANK(stage->bottomBank, gMonaBottomCells, gMonaBottomAnimations);
    LOAD_BANK(stage->topBank, gMonaTopCells, gMonaTopAnimations);
    gStageDisplay.main.priority[3] = 3;
    gStageDisplay.main.bg2.charBase = 2;
    gStageDisplay.sub.bg2.charBase = 2;
    for (int i = 0; i < MONA_SCORE_DIGITS; i++) {
        StageSprite *digit = &stage->scoreDigits[i];
        USE_BANK(&stage->scoreDigits[i], stage->topBank);
        stage->scoreDigits[i].target = STAGE_TOP_OBJ;
        SetSpriteAnimationIndex(&digit->image, MONA_SEQUENCE_DIGIT_0);
        stage->scoreDigits[i].x = i * 23 + 106;
        stage->scoreDigits[i].y = 48;
    }
    for (int i = 0; i < MONA_TORCHES; i++) {
        StageSprite *torch = &stage->torches[i];
        USE_BANK(&stage->torches[i], stage->topBank);
        stage->torches[i].target = STAGE_TOP_OBJ;
        SetSpriteAnimationIndex(&torch->image, MONA_SEQUENCE_TORCH);
    }
    for (int i = 0; i < MONA_TORCHES; i++) {
        StageSprite *torch = &stage->fallingTorches[i];
        USE_BANK(&stage->fallingTorches[i], stage->bottomBank);
        stage->fallingTorches[i].target = STAGE_BOTTOM_OBJ;
        SetSpriteAnimationIndex(&torch->image, MONA_SEQUENCE_FALLING_TORCH);
        torch->image.affine = 1;
        UpdateSpriteImageMatrix(&torch->image);
    }
    for (int i = 0; i < MONA_BATS; i++) {
        StageSprite *bat = &stage->bats[i];
        USE_BANK(&stage->bats[i], stage->bottomBank);
        stage->bats[i].target = STAGE_BOTTOM_OBJ;
        SetSpriteAnimationIndex(&bat->image, MONA_SEQUENCE_BAT);
        SetControlVisibility(bat, 0);
        bat->image.affine = 1;
        UpdateSpriteImageMatrix(&bat->image);
    }
    USE_BANK(&stage->corridorEnd, stage->bottomBank);
    stage->corridorEnd.target = STAGE_BOTTOM_OBJ;
    SetSpriteAnimationIndex(&stage->corridorEnd.image, MONA_SEQUENCE_DARK_GROWS);
    stage->corridorEnd.x = 128;
    stage->corridorEnd.y = 70;
    SetControlVisibility(&stage->corridorEnd, 0);
    SET_PRIORITY(stage->corridorEnd, 1);
    USE_BANK(&stage->explorers, stage->bottomBank);
    stage->explorers.target = STAGE_BOTTOM_OBJ;
    SetSpriteAnimationIndex(&stage->explorers.image, MONA_SEQUENCE_WALK_OUT);
    stage->explorers.x = 128;
    stage->explorers.y = 77;
    SET_PRIORITY(stage->explorers, 1);
    USE_BANK(&stage->templeFace, stage->topBank);
    stage->templeFace.target = STAGE_TOP_OBJ;
    SetSpriteAnimationIndex(&stage->templeFace.image, MONA_SEQUENCE_TEMPLE_FACE);
    stage->templeFace.x = 128;
    stage->templeFace.y = 85;
    for (int i = 0; i < 2; i++)
        SetControlVisibility(&stage->explorers + i, 0); /* and templeFace */
    USE_BANK(&stage->banner, stage->bottomBank);
    stage->banner.target = STAGE_BOTTOM_OBJ;
    SetSpriteAnimationIndex(&stage->banner.image, MONA_SEQUENCE_1UP);
    SetControlVisibility(&stage->banner, 0);
    for (int i = 0; i < MONA_SCORE_DIGITS; i++)
        AddDisplayChild(&stage->play.stepList, &stage->scoreDigits[i]);
    for (int i = 0; i < MONA_TORCHES; i++)
        AddDisplayChild(&stage->play.stepList, &stage->torches[i]);
    AddDisplayChild(&stage->play.stepList, &stage->corridorEnd);
    for (int i = 0; i < MONA_TORCHES; i++)
        AddDisplayChild(&stage->play.stepList, &stage->fallingTorches[i]);
    AddDisplayChild(&stage->play.stepList, &stage->banner);
    for (int i = 0; i < MONA_BATS; i++)
        AddDisplayChild(&stage->play.stepList, &stage->bats[i]);
    for (int i = 0; i < 2; i++)
        AddDisplayChild(&stage->play.gameOverPanel, &stage->explorers + i); /* and templeFace */
    USE_BANK(&stage->logo, stage->bottomBank);
    stage->logo.target = STAGE_BOTTOM_OBJ;
    SetSpriteAnimationIndex(&stage->logo.image, MONA_SEQUENCE_LOGO);
    SetControlVisibility(&stage->logo, 0);
    SET_PRIORITY(stage->logo, 1);
    AddDisplayChild(&stage->play.stepList, &stage->logo);
    LOAD_BANK(stage->shopBank, gMonaShopCells, gMonaShopAnimations);
    for (int i = 0; i < MONA_SHOP_SPRITES; i++) {
        USE_BANK(&stage->shopSprites[i], stage->shopBank);
        stage->shopSprites[i].target = STAGE_BOTTOM_OBJ;
        SetControlVisibility(&stage->shopSprites[i], 0);
    }
    for (int i = 0; i < MONA_SHOP_SPRITES; i++)
        AddDisplayChild(&stage->play.stepList, &stage->shopSprites[i]);
    StopSoundEffect(stage->sound, 0);
}
