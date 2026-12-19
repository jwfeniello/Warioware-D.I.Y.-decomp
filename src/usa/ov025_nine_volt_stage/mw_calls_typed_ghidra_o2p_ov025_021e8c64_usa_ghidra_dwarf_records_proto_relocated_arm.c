/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NineVoltStage_SetUp ov025_021e8c64_usa_ghidra_dwarf_records_proto_relocated
#define LoadScreenTilemap target_02009380_a4
#define FreeHeapLocked target_0200274c_a1
#define SetRomDirectory target_0200136c_a1
#define LoadScreenSoundGroup target_0200604c_a2
#define LoadCellBankFromMemory target_0200b2f4_a3
#define LoadAnimationBankFromMemory target_0200b3cc_a3
#define gSound target_020ca010
#define gSubBg3 target_021a0b5c
#define InitCanvasSurface target_01ff82f0_a3
#define FillCanvas target_01ff8398_a2
#define QueueCanvasToVram target_01ff87cc_a3
#define FillTilemapRange target_02008e20_a2
/* NAMES END */
#include "wwdiy/nine_volt_stage.h"

extern int SetRomDirectory(char *folder);
extern int FreeHeapLocked(void *block);
extern int LoadScreenSoundGroup(unsigned char *player, int soundGroup);
extern void *LoadCellBankFromMemory(int *bank, unsigned char *file, int);
extern void *LoadAnimationBankFromMemory(int *bank, unsigned char *file, int);
extern unsigned char gSound[];
extern BgLayer gSubBg3; /* sub BG3 */
extern void InitCanvasSurface(CanvasSurface *, int widthTiles, unsigned int heightTiles);
extern void FillCanvas(CanvasSurface *, int color);
extern void QueueCanvasToVram(CanvasSurface *, int target, int);
extern void FillTilemapRange(BgLayer *, unsigned short cell);
extern void LoadScreenTilemap(BgLayer *tilemap, const char *file, int, int);

#define NINE_VOLT_SOUND_GROUP 0x37
/* Registers a cell bank and its animations from the overlay's own data in
 * place of what a sprite set held. */
#define SET_SPRITE_SET(set, cellData, animationData) \
    if (stage->set.files[0] != 0) { \
        FreeHeapLocked(stage->set.files[0]); \
        stage->set.files[0] = 0; \
    } \
    if (stage->set.files[1] != 0) { \
        FreeHeapLocked(stage->set.files[1]); \
        stage->set.files[1] = 0; \
    } \
    file = LoadCellBankFromMemory(&stage->set.cells, cellData, 0); \
    stage->set.files[0] = file; \
    file = LoadAnimationBankFromMemory(&stage->set.animations, animationData, 0); \
    stage->set.files[1] = file;

/* setUp (slot 43): loads the tilemaps from Menu/GPNv, the cells and
 * animations of the three sprite sets and the stage's sounds. */
void NineVoltStage_SetUp(NineVoltStage *stage)
{
    void *file;
    int i;

    SetRomDirectory(gNineVoltFolder);
    InitCanvasSurface(&stage->blankTile, 1, 1);
    FillCanvas(&stage->blankTile, 0);
    i = 0;
    do {
        LoadScreenTilemap(&stage->introMain[i], gNineVoltIntroMainFiles[i], 0, 0);
        LoadScreenTilemap(&stage->introSub[i], gNineVoltIntroSubFiles[i], 0, 0);
        i = i + 1;
    } while (i < 5);
    i = 0;
    do {
        LoadScreenTilemap(&stage->openMain[i], gNineVoltOpenMainFiles[i], 0, 0);
        LoadScreenTilemap(&stage->openSub[i], gNineVoltOpenSubFiles[i], 0, 0);
        i = i + 1;
    } while (i < NINE_VOLT_OPEN_FRAMES);
    i = 0;
    do {
        LoadScreenTilemap(&stage->bossOpenMain[i], gNineVoltBossOpenMainFiles[i], 0, 0);
        LoadScreenTilemap(&stage->bossOpenSub[i], gNineVoltBossOpenSubFiles[i], 0, 0);
        i = i + 1;
    } while (i < NINE_VOLT_OPEN_FRAMES);
    i = 0;
    do {
        LoadScreenTilemap(&stage->pit[i], gNineVoltPitFiles[i], 0, 0);
        i = i + 1;
    } while (i < NINE_VOLT_PIT_FRAMES);
    LoadScreenTilemap(&stage->streetMain, gNineVoltStreetMainFile, 0, 0);
    LoadScreenTilemap(&stage->streetSub, gNineVoltStreetSubFile, 0, 0);
    LoadScreenTilemap(&stage->skyMain, gNineVoltSkyMainFile, 0, 0);
    LoadScreenTilemap(&stage->skySub, gNineVoltSkySubFile, 0, 0);
    LoadScreenTilemap(&stage->firstStreetMain, gNineVoltFirstStreetMainFile, 0, 0);
    LoadScreenTilemap(&stage->firstStreetSub, gNineVoltFirstStreetSubFile, 0, 0);
    LoadScreenTilemap(&stage->wonSkyMain, gNineVoltWonSkyMainFile, 0, 0);
    LoadScreenTilemap(&stage->wonSkySub, gNineVoltWonSkySubFile, 0, 0);
    LoadScreenTilemap(&stage->lostSkyMain, gNineVoltLostSkyMainFile, 0, 0);
    LoadScreenTilemap(&stage->lostSkySub, gNineVoltLostSkySubFile, 0, 0);
    LoadScreenTilemap(&stage->bossSkyMain, gNineVoltBossSkyMainFile, 0, 0);
    LoadScreenTilemap(&stage->bossSkySub, gNineVoltBossSkySubFile, 0, 0);
    LoadScreenTilemap(&stage->scoreStreetMain, gNineVoltScoreStreetMainFile, 0, 0);
    LoadScreenTilemap(&stage->scoreStreetSub, gNineVoltScoreStreetSubFile, 0, 0);
    LoadScreenTilemap(&stage->castleSkyMain, gNineVoltCastleSkyMainFile, 0, 0);
    LoadScreenTilemap(&stage->castleSkySub, gNineVoltCastleSkySubFile, 0, 0);
    LoadScreenTilemap(&stage->castleMain, gNineVoltCastleMainFile, 0, 0);
    LoadScreenTilemap(&stage->castleSub, gNineVoltCastleSubFile, 0, 0);
    QueueCanvasToVram(&stage->blankTile, STAGE_SUB_BG | 3, 0);
    FillTilemapRange(&gSubBg3, 0);
    SET_SPRITE_SET(mainSprites, gNineVoltMainCells, gNineVoltMainAnimations);
    SET_SPRITE_SET(subSprites, gNineVoltSubCells, gNineVoltSubAnimations);
    SET_SPRITE_SET(castle, gNineVoltCastleCells, gNineVoltCastleAnimations);
    LoadScreenSoundGroup(gSound, NINE_VOLT_SOUND_GROUP);
}
