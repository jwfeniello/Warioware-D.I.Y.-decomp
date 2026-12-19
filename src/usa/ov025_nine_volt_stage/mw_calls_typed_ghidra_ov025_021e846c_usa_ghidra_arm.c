/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructNineVoltStage ov025_021e846c_usa_ghidra
#define DestructTilemap target_02008c44
#define DestructSprite target_02012898
#define __cxa_vec_cleanup target_020b6020
#define DestructSoundPlayer target_02005b70
#define DestructMicrogameRuntimeSceneBase target_021deef0
#define DestructImageBuffer target_01ff81fc
#define FreeHeapLocked target_0200274c
/* NAMES END */
#include "wwdiy/nine_volt_stage.h"

extern int DestructSoundPlayer();
extern int DestructSprite();
extern int DestructMicrogameRuntimeSceneBase();
extern void *DestructImageBuffer();
extern void *DestructTilemap();
extern void FreeHeapLocked();
extern void __cxa_vec_cleanup();

#define FREE_FILE(file) \
    if ((file) != 0) { \
        FreeHeapLocked(file); \
        (file) = 0; \
    }

/* The destructor of 9-Volt's stage: frees the cell and animation files, then
 * destroys the members from the last to the first and the play scene. */
NineVoltStage *DestructNineVoltStage(NineVoltStage *stage)
{
    stage->play.vtable = gNineVoltStageVtable;
    *(void ***)(stage + 1) = gNineVoltStageVirtualBaseVtable;
    *(void ***)stage->play.control = gNineVoltStageControlVtable;
    FREE_FILE(stage->mainSprites.files[0]);
    FREE_FILE(stage->mainSprites.files[1]);
    FREE_FILE(stage->subSprites.files[0]);
    FREE_FILE(stage->subSprites.files[1]);
    FREE_FILE(stage->castle.files[0]);
    FREE_FILE(stage->castle.files[1]);
    DestructSoundPlayer(stage->sound);
    __cxa_vec_cleanup(stage->castleSprites, NINE_VOLT_CASTLE_SPRITES, sizeof(StageSprite), DestructSprite);
    __cxa_vec_cleanup(stage->topScoreDigits, NINE_VOLT_DIGITS, sizeof(StageSprite), DestructSprite);
    DestructSprite(&stage->goSign);
    DestructSprite(&stage->livesIcon);
    DestructSprite(&stage->nameLabel);
    DestructSprite(&stage->message);
    DestructSprite(&stage->powerUp);
    DestructSprite(&stage->eyes);
    DestructSprite(&stage->board);
    DestructSprite(&stage->coinSub);
    DestructSprite(&stage->coinMain);
    DestructSprite(&stage->block);
    DestructSprite(&stage->nineVolt);
    DestructSprite(&stage->livesLabel);
    __cxa_vec_cleanup(stage->scoreDigits, NINE_VOLT_DIGITS, sizeof(StageSprite), DestructSprite);
    DestructTilemap(&stage->castleSub);
    DestructTilemap(&stage->castleMain);
    DestructTilemap(&stage->castleSkySub);
    DestructTilemap(&stage->castleSkyMain);
    DestructTilemap(&stage->scoreStreetSub);
    DestructTilemap(&stage->scoreStreetMain);
    DestructTilemap(&stage->bossSkySub);
    DestructTilemap(&stage->bossSkyMain);
    DestructTilemap(&stage->lostSkySub);
    DestructTilemap(&stage->lostSkyMain);
    DestructTilemap(&stage->wonSkySub);
    DestructTilemap(&stage->wonSkyMain);
    DestructTilemap(&stage->firstStreetSub);
    DestructTilemap(&stage->firstStreetMain);
    DestructTilemap(&stage->skySub);
    DestructTilemap(&stage->skyMain);
    DestructTilemap(&stage->streetSub);
    DestructTilemap(&stage->streetMain);
    __cxa_vec_cleanup(stage->pit, NINE_VOLT_PIT_FRAMES, sizeof(BgLayer), DestructTilemap);
    __cxa_vec_cleanup(stage->bossOpenSub, NINE_VOLT_OPEN_FRAMES, sizeof(BgLayer), DestructTilemap);
    __cxa_vec_cleanup(stage->bossOpenMain, NINE_VOLT_OPEN_FRAMES, sizeof(BgLayer), DestructTilemap);
    __cxa_vec_cleanup(stage->openSub, NINE_VOLT_OPEN_FRAMES, sizeof(BgLayer), DestructTilemap);
    __cxa_vec_cleanup(stage->openMain, NINE_VOLT_OPEN_FRAMES, sizeof(BgLayer), DestructTilemap);
    __cxa_vec_cleanup(stage->introSub, 5, sizeof(BgLayer), DestructTilemap);
    __cxa_vec_cleanup(stage->introMain, 5, sizeof(BgLayer), DestructTilemap);
    DestructImageBuffer(&stage->blankTile);
    DestructMicrogameRuntimeSceneBase(stage, gNineVoltConstructionTables);
    return stage;
}
