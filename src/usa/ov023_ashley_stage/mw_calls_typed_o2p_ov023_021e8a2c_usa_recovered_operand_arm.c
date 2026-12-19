/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AshleyStage_SetUp ov023_021e8a2c_usa_recovered_operand
#define LoadScreenTilemap target_02009380_a4
#define LoadCellBankFromMemory target_0200b2f4_a3
#define LoadAnimationBankFromMemory target_0200b3cc_a3
#define LoadCanvasCharFileWithFormat target_01ff8540_a4
#define SetRomDirectory target_0200136c_a1
#define FreeHeapLocked target_0200274c_a1
#define LoadScreenSoundGroup target_0200604c_a2
#define LoadCellBankFile target_0200b288_a3
#define LoadAnimationBankFile target_0200b360_a3
#define InitCanvasSurface target_01ff82f0_a3
#define FillCanvas target_01ff8398_a2
#define QueueCanvasToVram target_01ff87cc_a3
#define FillTilemapRange target_02008e20_a2
#define gSound target_020ca010
/* NAMES END */
#define STAGE_OWN_PROTOTYPES
#include "wwdiy/ashley_stage.h"

#define gSubBg3 target_021a0b5c  /* gBgLayers[7] */
extern BgLayer gSubBg3;
int LoadCanvasCharFileWithFormat(CanvasSurface *, const char *file, int, int);
int SetRomDirectory(unsigned int folder);
int FreeHeapLocked(void *);
int LoadScreenSoundGroup(SoundSystem *sound, int group);
/* These four fill the last word of a PlaySpriteSet with a cell bank
 * ("Palette", .NCER) or an animation bank ("Texture", .NANR), from a file
 * by name or from one in memory, and return the heap block. */
void *LoadCellBankFile(int *cells, unsigned int file, int);
void *LoadAnimationBankFile(int *animations, unsigned int file, int);
void *LoadCellBankFromMemory(int *cells, unsigned char *file, int);
void *LoadAnimationBankFromMemory(int *animations, unsigned char *file, int);
void InitCanvasSurface(CanvasSurface *, int widthTiles, unsigned int heightTiles);
void FillCanvas(CanvasSurface *, int color);
void QueueCanvasToVram(CanvasSurface *, int target, int);
void FillTilemapRange(BgLayer *, unsigned short cell);
void LoadScreenTilemap(BgLayer *, const char *file, int, int);

#define FREE_FILE(file) \
    if ((file) != 0) { \
        FreeHeapLocked(file); \
        (file) = 0; \
    }

/* Loads the stage's graphics: the characters of the intro and the tilemaps
 * of every picture from Menu/GPAs, the sprites of the intro from there too
 * and the other three sprite sets from the overlay's data. Also probably
 * the sounds of group 0x36. */
void AshleyStage_SetUp(AshleyStage *stage)
{
    SetRomDirectory((unsigned int)gAshleyFolder);
    { int i = 0;
    do {
        LoadCanvasCharFileWithFormat(&stage->demoImages[i], gAshleyDemoImageFiles[i], 0, 0);
        i = i + 1;
    } while (i < ASHLEY_DEMO_IMAGES); }
    InitCanvasSurface(&stage->blankTile, 1, 1);
    FillCanvas(&stage->blankTile, 0);
    { int i = 0;
    do {
        LoadScreenTilemap(&stage->mainScreens[i], gAshleyMainScreenFiles[i], 0, 0);
        i = i + 1;
    } while (i < ASHLEY_MAIN_SCREENS); }
    { int i = 0;
    do {
        LoadScreenTilemap(&stage->subScreens[i], gAshleySubScreenFiles[i], 0, 0);
        i = i + 1;
    } while (i < ASHLEY_SUB_SCREENS); }
    { int i = 0;
    do {
        LoadScreenTilemap(&stage->mainDemoScreens[i], gAshleyMainDemoScreenFiles[i], 0, 0);
        i = i + 1;
    } while (i < ASHLEY_MAIN_DEMO_SCREENS); }
    { int i = 0;
    do {
        LoadScreenTilemap(&stage->subDemoScreens[i], gAshleySubDemoScreenFiles[i], 0, 0);
        i = i + 1;
    } while (i < ASHLEY_SUB_DEMO_SCREENS); }
    { int i = 0;
    do {
        LoadScreenTilemap(&stage->boutiqueScreens[i], gAshleyBoutiqueScreenFiles[i], 0, 0);
        i = i + 1;
    } while (i < ASHLEY_BOUTIQUE_SCREENS); }
    QueueCanvasToVram(&stage->blankTile, TARGET_SUB_BG3, 0);
    FillTilemapRange(&gSubBg3, 0);
    FREE_FILE(stage->demoSprites.files[0]);
    FREE_FILE(stage->demoSprites.files[1]);
    stage->demoSprites.files[0] =
        LoadCellBankFile(&stage->demoSprites.cells, (unsigned int)gAshleyDemoCellsFile, 0);
    stage->demoSprites.files[1] = LoadAnimationBankFile(
        &stage->demoSprites.animations, (unsigned int)gAshleyDemoAnimationsFile, 0);
    FREE_FILE(stage->mainSprites.files[0]);
    FREE_FILE(stage->mainSprites.files[1]);
    stage->mainSprites.files[0] =
        LoadCellBankFromMemory(&stage->mainSprites.cells, gAshleyMainCells, 0);
    stage->mainSprites.files[1] =
        LoadAnimationBankFromMemory(&stage->mainSprites.animations, gAshleyMainAnimations, 0);
    FREE_FILE(stage->subSprites.files[0]);
    FREE_FILE(stage->subSprites.files[1]);
    stage->subSprites.files[0] =
        LoadCellBankFromMemory(&stage->subSprites.cells, gAshleySubCells, 0);
    stage->subSprites.files[1] =
        LoadAnimationBankFromMemory(&stage->subSprites.animations, gAshleySubAnimations, 0);
    FREE_FILE(stage->boutiqueSprites.files[0]);
    FREE_FILE(stage->boutiqueSprites.files[1]);
    stage->boutiqueSprites.files[0] =
        LoadCellBankFromMemory(&stage->boutiqueSprites.cells, gAshleyBoutiqueCells, 0);
    stage->boutiqueSprites.files[1] =
        LoadAnimationBankFromMemory(&stage->boutiqueSprites.animations, gAshleyBoutiqueAnimations, 0);
    LoadScreenSoundGroup(&gSound, 0x36);
    STAGE_BOTTOM.bg01[1].charBase = 7;
    STAGE_TOP.bg01[1].charBase = 7;
    STAGE_SET_BG_PRIORITIES();
}
