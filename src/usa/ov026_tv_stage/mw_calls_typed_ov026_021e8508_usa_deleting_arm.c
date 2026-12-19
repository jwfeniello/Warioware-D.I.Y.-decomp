/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DeletingDestructTvStage ov026_021e8508_usa_deleting
#define DestructSprite target_02012898
#define DestructTilemap target_02008c44
#define __cxa_vec_cleanup target_020b6020
#define DestructSoundPlayer target_02005b70
#define DestructMicrogameRuntimeSceneBase target_021deef0
#define DestructImageBuffer target_01ff81fc
#define FreeHeapLocked target_0200274c
#define OperatorDelete_02002878 target_02002878
/* NAMES END */
#include "wwdiy/tv_stage.h"

extern int DestructSoundPlayer();
extern int DestructSprite();
extern int DestructMicrogameRuntimeSceneBase();
extern void *DestructImageBuffer();
extern void *DestructTilemap();
extern void FreeHeapLocked();
extern void __cxa_vec_cleanup();
extern void OperatorDelete_02002878(void *);
#define FREE_FILE(file) \
    if ((file) != 0) { \
        FreeHeapLocked(file); \
        (file) = 0; \
    }

/* The deleting destructor of the TV stage: DestructTvStage (021e82cc), then
 * operator delete. */
TvStage *DeletingDestructTvStage(TvStage *stage)
{
    stage->play.vtable = gTvStageVtable;
    *(void ***)(stage + 1) = gTvStageVirtualBaseVtable;
    *(void ***)stage->play.control = gTvStageControlVtable;
    FREE_FILE(stage->mainSprites.files[0]);
    FREE_FILE(stage->mainSprites.files[1]);
    FREE_FILE(stage->subSprites.files[0]);
    FREE_FILE(stage->subSprites.files[1]);
    DestructSprite(&stage->signal);
    DestructSprite(&stage->plate);
    DestructSprite(&stage->message);
    __cxa_vec_cleanup(stage->speakers, 2, sizeof(StageSprite), DestructSprite);
    __cxa_vec_cleanup(stage->mustache, 2, sizeof(StageSprite), DestructSprite);
    DestructSprite(&stage->unused432D4);
    DestructSprite(&stage->scoreBox);
    DestructSprite(&stage->emblem);
    __cxa_vec_cleanup(stage->dials, TV_DIALS, sizeof(StageSprite), DestructSprite);
    __cxa_vec_cleanup(stage->scoreDigits, TV_SCORE_DIGITS, sizeof(StageSprite), DestructSprite);
    DestructSoundPlayer(stage->sound);
    DestructTilemap(&stage->gameOverSub);
    DestructTilemap(&stage->gameOverMain);
    DestructTilemap(&stage->frameSub);
    DestructTilemap(&stage->frameMain);
    __cxa_vec_cleanup(stage->pictures, TV_PICTURES, sizeof(BgLayer), DestructTilemap);
    __cxa_vec_cleanup(stage->openSub, TV_OPEN_SUB_FRAMES, sizeof(BgLayer), DestructTilemap);
    __cxa_vec_cleanup(stage->openMain, TV_OPEN_MAIN_FRAMES, sizeof(BgLayer), DestructTilemap);
    DestructImageBuffer(&stage->blankTile);
    DestructMicrogameRuntimeSceneBase(stage, gTvStageConstructionTables);
    OperatorDelete_02002878(stage);
    return stage;
}
