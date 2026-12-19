/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructJimmyTStage ov022_021e8080_usa_m2c_sweep_sp2p4_byte
#define ConstructSpriteB target_02011758
#define ConstructArrayElements target_020b5f70
#define DestructSprite target_02012898
#define ConstructImageBuffer target_01ff81c4
#define ConstructTilemap target_02008c18
#define DestructTilemap target_02008c44
#define DestructImageBuffer target_01ff81fc
#define ConstructTask target_0200138c
#define ConstructSoundPlayer target_02005b54
/* NAMES END */
#include "wwdiy/jimmy_t_stage.h"

#define ConstructMicrogamePlayBase target_021de4e0

void ConstructImageBuffer();
void DestructImageBuffer();
void ConstructTask();
void ConstructSoundPlayer();
void ConstructSpriteB();
void DestructSprite();
void ConstructArrayElements();
void ConstructMicrogamePlayBase();
void ConstructTilemap();
void DestructTilemap();
extern void *gJimmyTStageBaseVtables[];
extern void *gJimmyTStageVtable[], *gJimmyTStageVirtualBaseVtable[], *gJimmyTStageControlVtable[];

/* The constructor: the virtual base (at the end of the object), the play
 * scene, then the stage's own members. */
void *ConstructJimmyTStage(JimmyTStage *stage) {
    ConstructTask(stage + 1);
    ConstructMicrogamePlayBase(stage, gJimmyTStageBaseVtables);
    *(void ***)stage = gJimmyTStageVtable;
    *(void ***)(stage + 1) = gJimmyTStageVirtualBaseVtable;
    *(void ***)stage->play.control = gJimmyTStageControlVtable;
    ConstructArrayElements(stage->introImages, JIMMY_INTRO_PICTURES, sizeof(CanvasSurface), ConstructImageBuffer, DestructImageBuffer);
    ConstructImageBuffer(&stage->blankImage);
    ConstructArrayElements(stage->introTilemaps, JIMMY_INTRO_PICTURES, sizeof(Tilemap), ConstructTilemap, DestructTilemap);
    ConstructArrayElements(stage->frameTilemaps, JIMMY_FRAMES, sizeof(Tilemap), ConstructTilemap, DestructTilemap);
    ConstructArrayElements(stage->scoreDigits, JIMMY_SCORE_DIGITS, sizeof(StageSprite), ConstructSpriteB, DestructSprite);
    ConstructArrayElements(stage->lifeNotes, JIMMY_NOTES, sizeof(StageSprite), ConstructSpriteB, DestructSprite);
    ConstructArrayElements(stage->sparkles, JIMMY_SPARKLES, sizeof(StageSprite), ConstructSpriteB, DestructSprite);
    ConstructSpriteB(&stage->hair);
    ConstructSpriteB(&stage->banner);
    ConstructSoundPlayer(stage->sound);
    ConstructSpriteB(&stage->introHand);
    ConstructSpriteB(&stage->introWords);
    ConstructSpriteB(&stage->logo);
    stage->bottomSprites.cellsFile = 0;
    stage->bottomSprites.animationsFile = 0;
    stage->bottomSprites.cells = 0;
    stage->bottomSprites.animations = 0;
    stage->topSprites.cellsFile = 0;
    stage->topSprites.animationsFile = 0;
    stage->topSprites.cells = 0;
    stage->topSprites.animations = 0;
    return stage;
}
