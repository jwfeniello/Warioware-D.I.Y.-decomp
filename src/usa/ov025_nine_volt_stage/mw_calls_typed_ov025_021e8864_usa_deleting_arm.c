/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DeletingDestructNineVoltStage ov025_021e8864_usa_deleting
#define DestructTilemap target_02008c44
#define DestructSprite target_02012898
#define DestroyArray target_020b6020
#define DestructSoundPlayer target_02005b70
#define DestructMicrogameRuntimeSceneBase target_021deef0
#define DestructImageBuffer target_01ff81fc
#define FreeHeapLocked target_0200274c
#define OperatorDelete_02002878 target_02002878
/* NAMES END */
#include "wwdiy/nine_volt_stage.h"

extern int DestructSoundPlayer();
extern int DestructSprite();
extern int DestructMicrogameRuntimeSceneBase();
extern void *DestructImageBuffer();
extern void *DestructTilemap();
extern void FreeHeapLocked();
extern void DestroyArray();
extern void OperatorDelete_02002878(void *);

#define FREE_FILE(file) \
    if ((file) != 0) { \
        FreeHeapLocked(file); \
        (file) = 0; \
    }

/* The deleting destructor of 9-Volt's stage: DestructNineVoltStage (021e846c),
 * then operator delete. */
NineVoltStage *DeletingDestructNineVoltStage(NineVoltStage *stage)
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
    DestroyArray(stage->castleSprites, NINE_VOLT_CASTLE_SPRITES, sizeof(StageSprite), DestructSprite);
    DestroyArray(stage->topScoreDigits, NINE_VOLT_DIGITS, sizeof(StageSprite), DestructSprite);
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
    DestroyArray(stage->scoreDigits, NINE_VOLT_DIGITS, sizeof(StageSprite), DestructSprite);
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
    DestroyArray(stage->pit, NINE_VOLT_PIT_FRAMES, sizeof(BgLayer), DestructTilemap);
    DestroyArray(stage->bossOpenSub, NINE_VOLT_OPEN_FRAMES, sizeof(BgLayer), DestructTilemap);
    DestroyArray(stage->bossOpenMain, NINE_VOLT_OPEN_FRAMES, sizeof(BgLayer), DestructTilemap);
    DestroyArray(stage->openSub, NINE_VOLT_OPEN_FRAMES, sizeof(BgLayer), DestructTilemap);
    DestroyArray(stage->openMain, NINE_VOLT_OPEN_FRAMES, sizeof(BgLayer), DestructTilemap);
    DestroyArray(stage->introSub, 5, sizeof(BgLayer), DestructTilemap);
    DestroyArray(stage->introMain, 5, sizeof(BgLayer), DestructTilemap);
    DestructImageBuffer(&stage->blankTile);
    DestructMicrogameRuntimeSceneBase(stage, gNineVoltConstructionTables);
    OperatorDelete_02002878(stage);
    return stage;
}
