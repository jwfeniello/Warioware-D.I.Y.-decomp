#include "wwdiy/nine_volt_stage.h"

int GetPaletteIndexForTarget(int target);
unsigned int LoadPaletteFromBuffer(PaletteBuffer *palette, unsigned char *data, int);
void SetRomDirectory(char *folder);
void PlaySoundIfEnabled(unsigned char *player, int sound);
void LoadPaletteFile(PaletteBuffer *palette, char *file, int);
void LoadCharacterGraphicsFile(int target, char *file, int, int);
void LoadCharacterGraphicsMemory(int target, unsigned char *chars, int, int);
void SetTilemapFormatAndSize(BgLayer *layer, short tilemapSize, int);
void CopyWholeTilemap(BgLayer *layer, int, BgLayer *tilemap);
void SetSpriteAnimationIndex(SpriteImage *image, short animation);
void QueueObjCharData(OamSystem *system, int target, unsigned char *chars, int offset, unsigned char compressed);
void SetControlVisibility(StageSprite *sprite, int visible);
void AddDisplayChild(PlayList *list, StageSprite *sprite);
void SetSpriteAnimParams(StageSprite *sprite, int cells, int animations, int firstTile);

/* startIntro (slot 44): the opening jingle and a black picture, like a console
 * just switched on; the sprites are placed, all of them hidden, for
 * NineVoltStage_IsIntroDone, which plays the intro. BG1 becomes 64 tiles wide
 * for the street. */
void NineVoltStage_StartIntro(NineVoltStage *stage) {
    int best;

    SetRomDirectory(gNineVoltFolder);
    gScreens[SCREEN_MAIN].bg1CharBase = 7;
    gScreens[SCREEN_SUB].bg1CharBase = 7;
    gScreens[SCREEN_MAIN].bg2CharBase = 6; /* BG2's character base */
    gScreens[SCREEN_SUB].bg2CharBase = 6;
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
    LoadCharacterGraphicsMemory(STAGE_BOTH_BG1, gNineVoltStreetChars, 0, 1);
    LoadCharacterGraphicsFile(STAGE_MAIN_BG2, gNineVoltIntroCharFile, 0, 0);
    LoadCharacterGraphicsFile(STAGE_SUB_BG2, gNineVoltIntroCharFile, 0, 0);
    CopyWholeTilemap(&gMainBg2, 0, &stage->introMain[NINE_VOLT_INTRO_BLACK]);
    CopyWholeTilemap(&gSubBg2, 0, &stage->introSub[NINE_VOLT_INTRO_BLACK]);
    gBgLayers[2].visible = 1;
    gBgLayers[6].visible = 1;
    stage->introStep = 0;
    stage->scroll = 0;
    stage->firstRound = 1;
    QueueObjCharData(&gOamSystem, GRAPHICS_MAIN_ENGINE, gNineVoltMainObjChars, 0, 1);
    QueueObjCharData(&gOamSystem, GRAPHICS_SUB_ENGINE, gNineVoltSubObjChars, 0, 1);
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
    best = (unsigned short)(gPlayHighScores ? *gPlayHighScores : 0);
    for (int i = 0; i < NINE_VOLT_DIGITS; i++) {
        SetSpriteAnimParams(&stage->topScoreDigits[i], stage->mainSprites.cells, stage->mainSprites.animations, 0);
        stage->topScoreDigits[i].target = STAGE_MAIN_OBJ;
        stage->topScoreDigits[i].x = 142 + 8 * i;
        stage->topScoreDigits[i].y = 92;
        SetControlVisibility(&stage->topScoreDigits[i], 0);
    }
    SetSpriteAnimationIndex(stage->topScoreDigits[0].image,
                            (short)(NINE_VOLT_ANIM_SMALL_DIGIT + best / 100 % 10));
    SetSpriteAnimationIndex(stage->topScoreDigits[1].image,
                            (short)(NINE_VOLT_ANIM_SMALL_DIGIT + best / 10 % 10));
    SetSpriteAnimationIndex(stage->topScoreDigits[2].image,
                            (short)(NINE_VOLT_ANIM_SMALL_DIGIT + best / 1 % 10));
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
    for (int i = 0; i < NINE_VOLT_DIGITS; i++)
        AddDisplayChild(&stage->play.stepList, &stage->topScoreDigits[i]);
    AddDisplayChild(&stage->play.stepList, &stage->livesLabel);
    AddDisplayChild(&stage->play.stepList, &stage->nameLabel);
    AddDisplayChild(&stage->play.stepList, &stage->livesIcon);
    PlaySoundIfEnabled(stage->play.music, NINE_VOLT_MUSIC_OPENING);
}
