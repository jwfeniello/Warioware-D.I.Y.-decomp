/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OrbulonStage_SetUp ov024_021e8e14_usa_recovered_operand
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
#include "wwdiy/orbulon_stage.h"

#define gSubBg3 target_021a0b5c  /* gBgLayers[7] */
extern BgLayer gSubBg3;
int LoadCanvasCharFileWithFormat(CanvasSurface *, const char *file, int, int);
int SetRomDirectory(unsigned int folder);
int FreeHeapLocked(void *);
int LoadScreenSoundGroup(SoundSystem *sound, int group);
/* These four fill the last word of a PlaySpriteSet with a cell bank
 * ("Palette", .NCER) or an animation bank ("Texture", .NANR), from a file
 * by name or from one in memory, and return the heap block. */
void *LoadCellBankFile(int *cells, char *file, int);
void *LoadAnimationBankFile(int *animations, char *file, int);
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
#define LOAD_SCREENS(screens, files, count) \
    { int i = 0; \
    do { \
        LoadScreenTilemap(&(screens)[i], (files)[i], 0, 0); \
        i = i + 1; \
    } while (i < (count)); }

/* Loads the stage's graphics: the characters of the broadcast and the
 * tilemaps of every picture from Menu/GPOb, the sprites of the broadcast
 * from there too and the other three sprite sets from the overlay's data.
 * Also probably the sounds of group 0x38. */
void OrbulonStage_SetUp(OrbulonStage *stage)
{
    SetRomDirectory((unsigned int)gOrbulonFolder);
    { int i = 0;
    do {
        LoadCanvasCharFileWithFormat(&stage->demoImages[i], gOrbulonDemoImageFiles[i], 0, 0);
        i = i + 1;
    } while (i < ORBULON_DEMO_IMAGES); }
    InitCanvasSurface(&stage->blankTile, 1, 1);
    FillCanvas(&stage->blankTile, 0);
    LOAD_SCREENS(stage->mainScreens, gOrbulonMainScreenFiles, ORBULON_MAIN_SCREENS);
    LOAD_SCREENS(stage->subScreens, gOrbulonSubScreenFiles, ORBULON_SUB_SCREENS);
    LOAD_SCREENS(stage->mainOpen, gOrbulonMainOpenFiles, ORBULON_MAIN_OPEN_STEPS);
    LOAD_SCREENS(stage->subOpen, gOrbulonSubOpenFiles, ORBULON_SUB_OPEN_STEPS);
    LOAD_SCREENS(stage->mainOpenRed, gOrbulonMainOpenRedFiles, ORBULON_MAIN_OPEN_SKY_STEPS);
    LOAD_SCREENS(stage->subOpenRed, gOrbulonSubOpenRedFiles, ORBULON_SUB_OPEN_SKY_STEPS);
    LOAD_SCREENS(stage->mainOpenViolet, gOrbulonMainOpenVioletFiles, ORBULON_MAIN_OPEN_SKY_STEPS);
    LOAD_SCREENS(stage->subOpenViolet, gOrbulonSubOpenVioletFiles, ORBULON_SUB_OPEN_SKY_STEPS);
    LoadScreenTilemap(&stage->newsMainScreen, gOrbulonNewsMainFile, 0, 0);
    LoadScreenTilemap(&stage->newsSubScreen, gOrbulonNewsSubFile, 0, 0);
    LoadScreenTilemap(&stage->logoScreen, gOrbulonLogoFile, 0, 0);
    LOAD_SCREENS(stage->demoScreens, gOrbulonDemoScreenFiles, ORBULON_DEMO_SCREENS);
    QueueCanvasToVram(&stage->blankTile, TARGET_SUB_BG3, 0);
    FillTilemapRange(&gSubBg3, 0);
    FREE_FILE(stage->demoSprites.files[0]);
    FREE_FILE(stage->demoSprites.files[1]);
    stage->demoSprites.files[0] =
        LoadCellBankFile(&stage->demoSprites.cells, gOrbulonDemoCellsFile, 0);
    stage->demoSprites.files[1] =
        LoadAnimationBankFile(&stage->demoSprites.animations, gOrbulonDemoAnimationsFile, 0);
    FREE_FILE(stage->mainSprites.files[0]);
    FREE_FILE(stage->mainSprites.files[1]);
    stage->mainSprites.files[0] =
        LoadCellBankFromMemory(&stage->mainSprites.cells, gOrbulonMainCells, 0);
    stage->mainSprites.files[1] =
        LoadAnimationBankFromMemory(&stage->mainSprites.animations, gOrbulonMainAnimations, 0);
    FREE_FILE(stage->subSprites.files[0]);
    FREE_FILE(stage->subSprites.files[1]);
    stage->subSprites.files[0] =
        LoadCellBankFromMemory(&stage->subSprites.cells, gOrbulonSubCells, 0);
    stage->subSprites.files[1] =
        LoadAnimationBankFromMemory(&stage->subSprites.animations, gOrbulonSubAnimations, 0);
    FREE_FILE(stage->newsSprites.files[0]);
    FREE_FILE(stage->newsSprites.files[1]);
    stage->newsSprites.files[0] =
        LoadCellBankFromMemory(&stage->newsSprites.cells, gOrbulonNewsCells, 0);
    stage->newsSprites.files[1] =
        LoadAnimationBankFromMemory(&stage->newsSprites.animations, gOrbulonNewsAnimations, 0);
    LoadScreenSoundGroup(&gSound, 0x38);
}
