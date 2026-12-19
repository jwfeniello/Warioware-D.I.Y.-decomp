/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define JimmyTStage_SetUp ov022_021e8608_usa_m2c_tables_sweep_sp2p4_array7_s
#define LoadScreenTilemap target_02009380
#define LoadCellBankFromMemory target_0200b2f4
#define LoadAnimationBankFromMemory target_0200b3cc
#define InitCanvasSurface target_01ff82f0
#define FillCanvas target_01ff8398
#define LoadCanvasCharFileWithFormat target_01ff8540
#define QueueCanvasToVram target_01ff87cc
#define SetRomDirectory target_0200136c
#define LoadScreenSoundGroup target_0200604c
#define FillTilemapRange target_02008e20
#define gSound target_020ca010
/* NAMES END */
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
