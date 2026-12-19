/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructTvStage ov026_021e8080_usa_m2c_records_sweep_sp2p4_byte
#define ConstructSpriteB target_02011758
#define ConstructTilemap target_02008c18
#define ConstructArrayElements target_020b5f70
#define DestructSprite target_02012898
#define DestructTilemap target_02008c44
#define ConstructSoundPlayer target_02005b54
#define ConstructImageBuffer target_01ff81c4
#define ConstructTask target_0200138c
/* NAMES END */
#include "wwdiy/tv_stage.h"

int DestructSprite(void *);
void *ConstructSoundPlayer(void *);
void *DestructTilemap(void *);
void *ConstructSpriteB(void *);
void *target_021de4e0(void *scene, void *constructionTables); /* the play scene's constructor (ov020) */
void ConstructImageBuffer(void *);
void ConstructTask(void *);
void ConstructTilemap(void *);
void ConstructArrayElements(void *array, int count, int size, void *construct, void *destruct);

/* The constructor of the TV stage (CreateScene, SCENE_MODE_PLAY): the virtual
 * base and the play scene first, then ov026's members. TvStage_SetUp loads
 * their contents. */
TvStage *ConstructTvStage(TvStage *stage) {
    void *destruct;

    ConstructTask(stage + 1);
    target_021de4e0(stage, gTvStageConstructionTables);
    stage->play.vtable = gTvStageVtable;
    *(void ***)(stage + 1) = gTvStageVirtualBaseVtable;
    *(void ***)stage->play.control = gTvStageControlVtable;
    ConstructImageBuffer(&stage->blankTile);
    destruct = DestructTilemap;
    ConstructArrayElements(stage->openMain, TV_OPEN_MAIN_FRAMES, sizeof(BgLayer), ConstructTilemap, destruct);
    destruct = DestructTilemap;
    ConstructArrayElements(stage->openSub, TV_OPEN_SUB_FRAMES, sizeof(BgLayer), ConstructTilemap, destruct);
    destruct = DestructTilemap;
    ConstructArrayElements(stage->pictures, TV_PICTURES, sizeof(BgLayer), ConstructTilemap, destruct);
    ConstructTilemap(&stage->frameMain);
    ConstructTilemap(&stage->frameSub);
    ConstructTilemap(&stage->gameOverMain);
    ConstructTilemap(&stage->gameOverSub);
    ConstructSoundPlayer(stage->sound);
    destruct = DestructSprite;
    ConstructArrayElements(stage->scoreDigits, TV_SCORE_DIGITS, sizeof(StageSprite), ConstructSpriteB, destruct);
    destruct = DestructSprite;
    ConstructArrayElements(stage->dials, TV_DIALS, sizeof(StageSprite), ConstructSpriteB, destruct);
    ConstructSpriteB(&stage->emblem);
    ConstructSpriteB(&stage->scoreBox);
    ConstructSpriteB(&stage->unused432D4);
    destruct = DestructSprite;
    ConstructArrayElements(stage->mustache, 2, sizeof(StageSprite), ConstructSpriteB, destruct);
    destruct = DestructSprite;
    ConstructArrayElements(stage->speakers, 2, sizeof(StageSprite), ConstructSpriteB, destruct);
    ConstructSpriteB(&stage->message);
    ConstructSpriteB(&stage->plate);
    ConstructSpriteB(&stage->signal);
    stage->mainSprites.files[0] = 0;
    stage->mainSprites.files[1] = 0;
    stage->mainSprites.cells = 0;
    stage->mainSprites.animations = 0;
    stage->subSprites.files[0] = 0;
    stage->subSprites.files[1] = 0;
    stage->subSprites.cells = 0;
    stage->subSprites.animations = 0;
    stage->style = TV_STYLE_SINGLE;
    stage->series = TV_SERIES_NONE;
    return stage;
}
