/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructMonaStage ov021_021e8080_usa_m2c_consensus_sweep_sp2p4_byte
#define ConstructSpriteB target_02011758
#define ConstructTilemap target_02008c18
#define ConstructArrayElements target_020b5f70
#define ConstructImageBuffer target_01ff81c4
#define DestructSprite target_02012898
#define DestructImageBuffer target_01ff81fc
#define ConstructSoundPlayer target_02005b54
#define DestructTilemap target_02008c44
#define ConstructTask target_0200138c
/* NAMES END */
#include "wwdiy/mona_stage.h"

#define ConstructMicrogamePlayBase target_021de4e0

int DestructSprite(void *);
void *DestructImageBuffer(void *);
void *ConstructSoundPlayer(void *);
void *DestructTilemap(void *);
void *ConstructSpriteB(void *);
void *ConstructMicrogamePlayBase(void *, void *);
void ConstructImageBuffer(void *);
void ConstructTask(void *);
void ConstructTilemap(void *);
void ConstructArrayElements(void *, int, int, void *, void *);
extern void *gMonaStageBaseVtables[];
extern void *gMonaStageVtable[], *gMonaStageVirtualBaseVtable[], *gMonaStageControlVtable[];

#define CONSTRUCT_TILEMAPS(member, count) \
    ConstructArrayElements(stage->member, count, sizeof(Tilemap), ConstructTilemap, DestructTilemap)
#define CONSTRUCT_SPRITES(member, count) \
    ConstructArrayElements(stage->member, count, sizeof(StageSprite), ConstructSpriteB, DestructSprite)

/* The constructor: the virtual base (at the end of the object), the play
 * scene, then the stage's own members. */
void *ConstructMonaStage(MonaStage *stage) {
    ConstructTask(stage + 1);
    ConstructMicrogamePlayBase(stage, gMonaStageBaseVtables);
    *(void ***)stage = gMonaStageVtable;
    *(void ***)(stage + 1) = gMonaStageVirtualBaseVtable;
    *(void ***)stage->play.control = gMonaStageControlVtable;
    ConstructArrayElements(stage->jungleImages, 3, sizeof(CanvasSurface), ConstructImageBuffer, DestructImageBuffer);
    ConstructImageBuffer(&stage->templeImage);
    ConstructImageBuffer(&stage->blankImage);
    CONSTRUCT_TILEMAPS(jungleTilemaps, 3);
    ConstructTilemap(&stage->templeTilemap);
    CONSTRUCT_TILEMAPS(walkBottom, 6);
    CONSTRUCT_TILEMAPS(walkTop, 6);
    CONSTRUCT_TILEMAPS(wonBottom, 4);
    CONSTRUCT_TILEMAPS(wonTop, 4);
    CONSTRUCT_TILEMAPS(lostBottom, 4);
    CONSTRUCT_TILEMAPS(lostTop, 4);
    ConstructTilemap(&stage->shopBottom);
    ConstructTilemap(&stage->shopTop);
    CONSTRUCT_TILEMAPS(zoomBottom, 6);
    CONSTRUCT_TILEMAPS(zoomTop, 4);
    CONSTRUCT_TILEMAPS(lightBottom, 6);
    CONSTRUCT_TILEMAPS(swayLight, 6);
    CONSTRUCT_TILEMAPS(lightTop, 3);
    ConstructSoundPlayer(stage->sound);
    CONSTRUCT_SPRITES(filmSprites, MONA_FILM_SPRITES);
    CONSTRUCT_SPRITES(scoreDigits, MONA_SCORE_DIGITS);
    CONSTRUCT_SPRITES(torches, MONA_TORCHES);
    CONSTRUCT_SPRITES(fallingTorches, MONA_TORCHES);
    CONSTRUCT_SPRITES(bats, MONA_BATS);
    ConstructSpriteB(&stage->corridorEnd);
    /* explorers and templeFace: an array of two in the original. */
    ConstructArrayElements(&stage->explorers, 2, sizeof(StageSprite), ConstructSpriteB, DestructSprite);
    ConstructSpriteB(&stage->logo);
    CONSTRUCT_SPRITES(shopSprites, MONA_SHOP_SPRITES);
    ConstructSpriteB(&stage->banner);
    stage->filmBank.cellsFile = 0;
    stage->filmBank.animationsFile = 0;
    stage->filmBank.cells = 0;
    stage->filmBank.animations = 0;
    stage->bottomBank.cellsFile = 0;
    stage->bottomBank.animationsFile = 0;
    stage->bottomBank.cells = 0;
    stage->bottomBank.animations = 0;
    stage->topBank.cellsFile = 0;
    stage->topBank.animationsFile = 0;
    stage->topBank.cells = 0;
    stage->topBank.animations = 0;
    stage->shopBank.cellsFile = 0;
    stage->shopBank.animationsFile = 0;
    stage->shopBank.cells = 0;
    stage->shopBank.animations = 0;
    return stage;
}
