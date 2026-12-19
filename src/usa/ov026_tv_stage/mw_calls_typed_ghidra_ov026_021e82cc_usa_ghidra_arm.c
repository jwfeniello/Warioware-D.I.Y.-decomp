/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructTvStage ov026_021e82cc_usa_ghidra
#define DestructSprite target_02012898
#define DestructTilemap target_02008c44
#define DestroyArray target_020b6020
#define DestructSoundPlayer target_02005b70
#define DestructMicrogameRuntimeSceneBase target_021deef0
#define DestructImageBuffer target_01ff81fc
#define FreeHeapLocked target_0200274c
/* NAMES END */
#include "wwdiy/tv_stage.h"

extern int DestructSoundPlayer();
extern int DestructSprite();
extern int DestructMicrogameRuntimeSceneBase();
extern void *DestructImageBuffer();
extern void *DestructTilemap();
extern void FreeHeapLocked();
extern void DestroyArray();

#define FREE_FILE(file) \
    if ((file) != 0) { \
        FreeHeapLocked(file); \
        (file) = 0; \
    }

/* The destructor of the TV stage: frees the cell and animation files, then
 * destroys the members from the last to the first and the play scene. */
TvStage *DestructTvStage(TvStage *stage)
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
    DestroyArray(stage->speakers, 2, sizeof(StageSprite), DestructSprite);
    DestroyArray(stage->mustache, 2, sizeof(StageSprite), DestructSprite);
    DestructSprite(&stage->unused432D4);
    DestructSprite(&stage->scoreBox);
    DestructSprite(&stage->emblem);
    DestroyArray(stage->dials, TV_DIALS, sizeof(StageSprite), DestructSprite);
    DestroyArray(stage->scoreDigits, TV_SCORE_DIGITS, sizeof(StageSprite), DestructSprite);
    DestructSoundPlayer(stage->sound);
    DestructTilemap(&stage->gameOverSub);
    DestructTilemap(&stage->gameOverMain);
    DestructTilemap(&stage->frameSub);
    DestructTilemap(&stage->frameMain);
    DestroyArray(stage->pictures, TV_PICTURES, sizeof(BgLayer), DestructTilemap);
    DestroyArray(stage->openSub, TV_OPEN_SUB_FRAMES, sizeof(BgLayer), DestructTilemap);
    DestroyArray(stage->openMain, TV_OPEN_MAIN_FRAMES, sizeof(BgLayer), DestructTilemap);
    DestructImageBuffer(&stage->blankTile);
    DestructMicrogameRuntimeSceneBase(stage, gTvStageConstructionTables);
    return stage;
}
