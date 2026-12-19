/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructJimmyTStage ov022_021e8250_usa_ghidra
#define DestructSprite target_02012898
#define __cxa_vec_cleanup target_020b6020
#define DestructImageBuffer target_01ff81fc
#define DestructTilemap target_02008c44
#define DestructSoundPlayer target_02005b70
#define DestructMicrogameRuntimeSceneBase target_021deef0
#define FreeHeapLocked target_0200274c
/* NAMES END */
#include "wwdiy/jimmy_t_stage.h"

extern void DestructSoundPlayer();
extern int DestructSprite();
extern void DestructMicrogameRuntimeSceneBase();
extern void *DestructImageBuffer();
extern void *DestructTilemap();
extern void FreeHeapLocked();
extern void __cxa_vec_cleanup();
extern void *gJimmyTStageBaseVtables[];
extern void *gJimmyTStageVtable[], *gJimmyTStageVirtualBaseVtable[], *gJimmyTStageControlVtable[];

#define FREE_BANK_FILE(file) \
    if ((file) != 0) { \
        FreeHeapLocked(file); \
        (file) = 0; \
    }

/* The destructor without the virtual base: frees the sprite bank files and
 * destroys the members in reverse order. */
JimmyTStage *DestructJimmyTStage(JimmyTStage *stage)
{
    *(void ***)stage = gJimmyTStageVtable;
    *(void ***)(stage + 1) = gJimmyTStageVirtualBaseVtable;
    *(void ***)stage->play.control = gJimmyTStageControlVtable;
    FREE_BANK_FILE(stage->bottomSprites.cellsFile)
    FREE_BANK_FILE(stage->bottomSprites.animationsFile)
    FREE_BANK_FILE(stage->topSprites.cellsFile)
    FREE_BANK_FILE(stage->topSprites.animationsFile)
    DestructSprite(&stage->logo);
    DestructSprite(&stage->introWords);
    DestructSprite(&stage->introHand);
    DestructSoundPlayer(stage->sound);
    DestructSprite(&stage->banner);
    DestructSprite(&stage->hair);
    __cxa_vec_cleanup(stage->sparkles, JIMMY_SPARKLES, sizeof(StageSprite), DestructSprite);
    __cxa_vec_cleanup(stage->lifeNotes, JIMMY_NOTES, sizeof(StageSprite), DestructSprite);
    __cxa_vec_cleanup(stage->scoreDigits, JIMMY_SCORE_DIGITS, sizeof(StageSprite), DestructSprite);
    __cxa_vec_cleanup(stage->frameTilemaps, JIMMY_FRAMES, sizeof(Tilemap), DestructTilemap);
    __cxa_vec_cleanup(stage->introTilemaps, JIMMY_INTRO_PICTURES, sizeof(Tilemap), DestructTilemap);
    DestructImageBuffer(&stage->blankImage);
    __cxa_vec_cleanup(stage->introImages, JIMMY_INTRO_PICTURES, sizeof(CanvasSurface), DestructImageBuffer);
    DestructMicrogameRuntimeSceneBase(stage, gJimmyTStageBaseVtables);
    return stage;
}
