/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NineVoltStage_StartIntro ov025_021e91e4_usa_boundedarrays_v0
#define SetControlVisibility target_0200ea20
#define AddDisplayChild target_02010eb0
#define SetSpriteAnimParams target_020118bc
#define SetSpriteAnimationIndex target_0200aa2c
#define gScreens target_020c94f4
#define GetPaletteIndexForTarget target_02007eb0
#define gPalettes target_021a0a6c
#define _s32_div_f target_020b3f68
#define LoadPaletteFromBuffer target_02007b0c
#define LoadPaletteFile target_02007a58
#define LoadCharacterGraphicsFile target_020088e0
#define SetTilemapFormatAndSize target_02008ddc
#define LoadTileResourceAt target_02008fac
#define QueueObjCharData target_0200b1c0
#define SetRomDirectory target_0200136c
#define PlaySoundIfEnabled target_02005b84
#define LoadSceneBackgroundCharData target_02008a28
#define gBgLayers target_021a0ad0
#define gOamSystem target_021a0b70
#define gPlayHighScores target_021a2c6c
#define gMainBg1 target_021a0ae4
#define gSubBg1 target_021a0b34
/* NAMES END */
#include "wwdiy/nine_volt_stage.h"

/* The division routine returns the quotient and, in the second register, the
 * remainder. */
#define REMAINDER(value) ((unsigned int)((unsigned long long)(value) >> 32))
extern unsigned long long target_020b3f68_pair();
int GetPaletteIndexForTarget(int target);
int _s32_div_f(int, int);
unsigned int LoadPaletteFromBuffer(PaletteBuffer *palette, unsigned char *data, int);
void SetRomDirectory(char *folder);
void PlaySoundIfEnabled(unsigned char *player, int sound);
void LoadPaletteFile(PaletteBuffer *palette, char *file, int);
void LoadCharacterGraphicsFile(int target, char *file, int, int);
void LoadSceneBackgroundCharData(int target, unsigned char *chars, int, int);
void SetTilemapFormatAndSize(BgLayer *layer, short tilemapSize, int);
void LoadTileResourceAt(BgLayer *layer, int, BgLayer *tilemap);
void SetSpriteAnimationIndex(SpriteImage *image, short animation);
void QueueObjCharData(OamSystem *system, int target, unsigned char *chars, int offset, unsigned char compressed);
void SetControlVisibility(StageSprite *sprite, int visible);
void AddDisplayChild(PlayList *list, StageSprite *sprite);
void SetSpriteAnimParams(StageSprite *sprite, int cells, int animations, int firstTile);

/* Not byte-matched yet.
 *
 * startIntro (slot 44): the opening jingle and a black picture, like a console
 * just switched on; the sprites are placed, all of them hidden, for
 * NineVoltStage_IsIntroDone, which plays the intro. BG1 becomes 64 tiles wide
 * for the street. */
void NineVoltStage_StartIntro(NineVoltStage *stage) {
    unsigned char compressed;
    int best;
    unsigned short topScore;
    int i;

    SetRomDirectory(gNineVoltFolder);
    gScreens[SCREEN_MAIN].bg1CharBase = 7;
    gScreens[SCREEN_SUB].bg1CharBase = 7;
    gScreens[SCREEN_MAIN].unknown48 = 6; /* BG2's character base */
    gScreens[SCREEN_SUB].unknown48 = 6;
    gScreens[SCREEN_MAIN].layers = SCREEN_LAYER_BG0 | SCREEN_LAYER_BG2 | SCREEN_LAYER_OBJ;
    gScreens[SCREEN_SUB].layers = SCREEN_LAYER_BG0 | SCREEN_LAYER_BG2 | SCREEN_LAYER_OBJ;
    gScreens[SCREEN_MAIN].bgScroll[1][0] = 0;
    gScreens[SCREEN_SUB].bgScroll[1][0] = 0;
    STAGE_BG_PRIORITY(SCREEN_MAIN, 0) = 0;
    STAGE_BG_PRIORITY(SCREEN_MAIN, 1) = 1;
    STAGE_BG_PRIORITY(SCREEN_MAIN, 2) = 1;
    STAGE_BG_PRIORITY(SCREEN_SUB, 0) = 0;
    STAGE_BG_PRIORITY(SCREEN_SUB, 1) = 1;
    STAGE_BG_PRIORITY(SCREEN_SUB, 2) = 1;
    STAGE_BG1_SIZE(SCREEN_MAIN) = 1;
    SetTilemapFormatAndSize(&gMainBg1, TILEMAP_SIZE_64x32, 0);
    STAGE_BG1_SIZE(SCREEN_SUB) = 1;
    SetTilemapFormatAndSize(&gSubBg1, TILEMAP_SIZE_64x32, 0);
    LoadPaletteFile(&gPalettes[GetPaletteIndexForTarget(STAGE_MAIN_BG)], gNineVoltIntroPaletteFile, 0);
    LoadPaletteFile(&gPalettes[GetPaletteIndexForTarget(STAGE_SUB_BG)], gNineVoltIntroPaletteFile, 0);
    LoadSceneBackgroundCharData(STAGE_BOTH_BG1, gNineVoltStreetChars, 0, 1);
    LoadCharacterGraphicsFile(STAGE_MAIN_BG2, gNineVoltIntroCharFile, 0, 0);
    LoadCharacterGraphicsFile(STAGE_SUB_BG2, gNineVoltIntroCharFile, 0, 0);
    LoadTileResourceAt(&gMainBg2, 0, &stage->introMain[NINE_VOLT_INTRO_BLACK]);
    LoadTileResourceAt(&gSubBg2, 0, &stage->introSub[NINE_VOLT_INTRO_BLACK]);
    gBgLayers[2].visible = 1;
    gBgLayers[6].visible = 1;
    stage->introStep = 0;
    stage->scroll = 0;
    stage->firstRound = 1;
    compressed = 1;
    QueueObjCharData(&gOamSystem, GRAPHICS_MAIN_ENGINE, gNineVoltMainObjChars, 0, compressed);
    compressed = 1;
    QueueObjCharData(&gOamSystem, GRAPHICS_SUB_ENGINE, gNineVoltSubObjChars, 0, compressed);
    LoadPaletteFromBuffer(&gPalettes[GetPaletteIndexForTarget(STAGE_MAIN_OBJ)], gNineVoltObjPalette, 0);
    LoadPaletteFromBuffer(&gPalettes[GetPaletteIndexForTarget(STAGE_SUB_OBJ)], gNineVoltObjPalette, 0);
    SetSpriteAnimParams(&stage->nineVolt, stage->mainSprites.cells, stage->mainSprites.animations, 0);
    stage->nineVolt.target = STAGE_MAIN_OBJ;
    SetSpriteAnimationIndex(stage->nineVolt.image, NINE_VOLT_ANIM_RIDE);
    stage->nineVolt.x = 0;
    stage->nineVolt.y = 0;
    SetControlVisibility(&stage->nineVolt, 0);
    SetSpriteAnimParams(&stage->board, stage->mainSprites.cells, stage->mainSprites.animations, 0);
    stage->board.target = STAGE_MAIN_OBJ;
    SetControlVisibility(&stage->board, 0);
    SetSpriteAnimParams(&stage->message, stage->mainSprites.cells, stage->mainSprites.animations, 0);
    stage->message.target = STAGE_MAIN_OBJ;
    SetControlVisibility(&stage->message, 0);
    if (gPlayHighScores != 0) {
        best = *gPlayHighScores;
    } else {
        best = 0;
    }
    topScore = best;
    i = 0;
    do {
        SetSpriteAnimParams(&stage->topScoreDigits[i], stage->mainSprites.cells, stage->mainSprites.animations, 0);
        stage->topScoreDigits[i].target = STAGE_MAIN_OBJ;
        stage->topScoreDigits[i].x = (short)(i * 8 + 142);
        stage->topScoreDigits[i].y = 92;
        SetControlVisibility(&stage->topScoreDigits[i], 0);
        i += 1;
    } while (i < NINE_VOLT_DIGITS);
    SetSpriteAnimationIndex(stage->topScoreDigits[0].image,
                            (short)(REMAINDER(target_020b3f68_pair(_s32_div_f((int)topScore, 100), 10)) + NINE_VOLT_ANIM_SMALL_DIGIT));
    SetSpriteAnimationIndex(stage->topScoreDigits[1].image,
                            (short)(REMAINDER(target_020b3f68_pair(_s32_div_f((int)topScore, 10), 10)) + NINE_VOLT_ANIM_SMALL_DIGIT));
    SetSpriteAnimationIndex(stage->topScoreDigits[2].image,
                            (short)(REMAINDER(target_020b3f68_pair((int)topScore, 10)) + NINE_VOLT_ANIM_SMALL_DIGIT));
    SetSpriteAnimParams(&stage->goSign, stage->subSprites.cells, stage->subSprites.animations, 0);
    stage->goSign.target = STAGE_SUB_OBJ;
    SetControlVisibility(&stage->goSign, 0);
    SetSpriteAnimParams(&stage->livesLabel, stage->subSprites.cells, stage->subSprites.animations, 0);
    stage->livesLabel.target = STAGE_SUB_OBJ;
    SetSpriteAnimationIndex(stage->livesLabel.image, NINE_VOLT_SUB_LIVES + 4);
    stage->livesLabel.x = 120;
    stage->livesLabel.y = 20;
    SetControlVisibility(&stage->livesLabel, 0);
    SetSpriteAnimParams(&stage->nameLabel, stage->subSprites.cells, stage->subSprites.animations, 0);
    stage->nameLabel.target = STAGE_SUB_OBJ;
    SetSpriteAnimationIndex(stage->nameLabel.image, NINE_VOLT_SUB_NAME);
    stage->nameLabel.x = 48;
    stage->nameLabel.y = 20;
    SetControlVisibility(&stage->nameLabel, 0);
    SetSpriteAnimParams(&stage->livesIcon, stage->subSprites.cells, stage->subSprites.animations, 0);
    stage->livesIcon.target = STAGE_SUB_OBJ;
    SetSpriteAnimationIndex(stage->livesIcon.image, NINE_VOLT_SUB_HELMET);
    stage->livesIcon.x = 96;
    stage->livesIcon.y = 21;
    SetControlVisibility(&stage->livesIcon, 0);
    AddDisplayChild(&stage->play.stepList, &stage->message);
    AddDisplayChild(&stage->play.stepList, &stage->nineVolt);
    AddDisplayChild(&stage->play.stepList, &stage->board);
    AddDisplayChild(&stage->play.stepList, &stage->goSign);
    i = 0;
    do {
        AddDisplayChild(&stage->play.stepList, &stage->topScoreDigits[i]);
        i += 1;
    } while (i < NINE_VOLT_DIGITS);
    AddDisplayChild(&stage->play.stepList, &stage->livesLabel);
    AddDisplayChild(&stage->play.stepList, &stage->nameLabel);
    AddDisplayChild(&stage->play.stepList, &stage->livesIcon);
    PlaySoundIfEnabled(stage->play.music, NINE_VOLT_MUSIC_OPENING);
}
