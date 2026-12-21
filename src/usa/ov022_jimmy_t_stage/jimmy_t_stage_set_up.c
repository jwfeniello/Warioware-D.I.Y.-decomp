#include "wwdiy/jimmy_t_stage.h"

void InitCanvasSurface();
void FillCanvas();
void LoadCanvasCharFileWithFormat();
void QueueCanvasToVram();
void SetRomDirectory();
void LoadScreenSoundGroup();
void FillTilemapRange();
void LoadScreenTilemap();
int LoadCellBankFromMemory();
int LoadAnimationBankFromMemory();
extern char gJimmyTDirectory[];
extern char *gJimmyTIntroImageFiles[], *gJimmyTIntroTilemapFiles[], *gJimmyTFrameTilemapFiles[];
extern u8 gJimmyTBottomSpriteCells[], gJimmyTBottomSpriteAnimations[];
extern u8 gJimmyTTopSpriteCells[], gJimmyTTopSpriteAnimations[];

/* Hook setUp: loads the pictures of the intro and the tilemaps of all 95
 * stage frames from the ROM (E/Menu/GPJm), clears BG3 of the top screen,
 * and loads the two sprite banks, which are in the overlay. Sound group
 * 0x34 is probably the stage's sounds. */
void JimmyTStage_SetUp(JimmyTStage *stage) {
    int i;
    int j;
    int k;

    SetRomDirectory(gJimmyTDirectory);
    i = 0;
    do {
        LoadCanvasCharFileWithFormat(&stage->introImages[i], gJimmyTIntroImageFiles[i], 0, 0);
        i += 1;
    } while (i < JIMMY_INTRO_PICTURES);
    InitCanvasSurface(&stage->blankImage, 1, 1);
    FillCanvas(&stage->blankImage, 0);
    j = 0;
    do {
        LoadScreenTilemap(&stage->introTilemaps[j], gJimmyTIntroTilemapFiles[j], 0, 0);
        j += 1;
    } while (j < JIMMY_INTRO_PICTURES);
    k = 0;
    do {
        LoadScreenTilemap(&stage->frameTilemaps[k], gJimmyTFrameTilemapFiles[k], 0, 0);
        k += 1;
    } while (k < JIMMY_FRAMES);
    QueueCanvasToVram(&stage->blankImage, STAGE_TOP_BG | 3, 0);
    FillTilemapRange(&gSubBg3, 0);
    /* These two load a cell bank and an animation bank, not a palette and
     * a texture (GPJm's NCER and NANR files). */
    stage->bottomSprites.cellsFile = (void *)LoadCellBankFromMemory(&stage->bottomSprites.cells, gJimmyTBottomSpriteCells, 0);
    stage->bottomSprites.animationsFile = (void *)LoadAnimationBankFromMemory(&stage->bottomSprites.animations, gJimmyTBottomSpriteAnimations, 0);
    stage->topSprites.cellsFile = (void *)LoadCellBankFromMemory(&stage->topSprites.cells, gJimmyTTopSpriteCells, 0);
    stage->topSprites.animationsFile = (void *)LoadAnimationBankFromMemory(&stage->topSprites.animations, gJimmyTTopSpriteAnimations, 0);
    LoadScreenSoundGroup(&gSound, 0x34);
}
