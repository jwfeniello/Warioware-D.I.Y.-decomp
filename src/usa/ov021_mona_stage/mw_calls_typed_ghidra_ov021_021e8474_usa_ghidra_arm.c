/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructMonaStage ov021_021e8474_usa_ghidra
#define DestructSprite target_02012898
#define DestructTilemap target_02008c44
#define __cxa_vec_cleanup target_020b6020
#define DestructImageBuffer target_01ff81fc
#define DestructSoundPlayer target_02005b70
#define DestructMicrogameRuntimeSceneBase target_021deef0
#define FreeHeapLocked target_0200274c
/* NAMES END */
#include "wwdiy/mona_stage.h"

extern int DestructSoundPlayer();
extern int DestructSprite();
extern int DestructMicrogameRuntimeSceneBase();
extern void *DestructImageBuffer();
extern void *DestructTilemap();
extern void FreeHeapLocked();
extern void __cxa_vec_cleanup();
extern void *gMonaStageBaseVtables[];
extern void *gMonaStageVtable[], *gMonaStageVirtualBaseVtable[], *gMonaStageControlVtable[];

#define FREE_BANK_FILE(file) \
    if ((file) != 0) { \
        FreeHeapLocked(file); \
        (file) = 0; \
    }
#define DESTROY_TILEMAPS(member, count) \
    __cxa_vec_cleanup(stage->member, count, sizeof(Tilemap), DestructTilemap)
#define DESTROY_SPRITES(member, count) \
    __cxa_vec_cleanup(stage->member, count, sizeof(StageSprite), DestructSprite)

/* The destructor without the virtual base: frees the sprite bank files and
 * destroys the members in reverse order. */
MonaStage *DestructMonaStage(MonaStage *stage)
{
    *(void ***)stage = gMonaStageVtable;
    *(void ***)(stage + 1) = gMonaStageVirtualBaseVtable;
    *(void ***)stage->play.control = gMonaStageControlVtable;
    FREE_BANK_FILE(stage->filmBank.cellsFile)
    FREE_BANK_FILE(stage->filmBank.animationsFile)
    FREE_BANK_FILE(stage->bottomBank.cellsFile)
    FREE_BANK_FILE(stage->bottomBank.animationsFile)
    FREE_BANK_FILE(stage->topBank.cellsFile)
    FREE_BANK_FILE(stage->topBank.animationsFile)
    FREE_BANK_FILE(stage->shopBank.cellsFile)
    FREE_BANK_FILE(stage->shopBank.animationsFile)
    DestructSprite(&stage->banner);
    DESTROY_SPRITES(shopSprites, MONA_SHOP_SPRITES);
    DestructSprite(&stage->logo);
    /* explorers and templeFace: an array of two in the original. */
    __cxa_vec_cleanup(&stage->explorers, 2, sizeof(StageSprite), DestructSprite);
    DestructSprite(&stage->corridorEnd);
    DESTROY_SPRITES(bats, MONA_BATS);
    DESTROY_SPRITES(fallingTorches, MONA_TORCHES);
    DESTROY_SPRITES(torches, MONA_TORCHES);
    DESTROY_SPRITES(scoreDigits, MONA_SCORE_DIGITS);
    DESTROY_SPRITES(filmSprites, MONA_FILM_SPRITES);
    DestructSoundPlayer(stage->sound);
    DESTROY_TILEMAPS(lightTop, 3);
    DESTROY_TILEMAPS(swayLight, 6);
    DESTROY_TILEMAPS(lightBottom, 6);
    DESTROY_TILEMAPS(zoomTop, 4);
    DESTROY_TILEMAPS(zoomBottom, 6);
    DestructTilemap(&stage->shopTop);
    DestructTilemap(&stage->shopBottom);
    DESTROY_TILEMAPS(lostTop, 4);
    DESTROY_TILEMAPS(lostBottom, 4);
    DESTROY_TILEMAPS(wonTop, 4);
    DESTROY_TILEMAPS(wonBottom, 4);
    DESTROY_TILEMAPS(walkTop, 6);
    DESTROY_TILEMAPS(walkBottom, 6);
    DestructTilemap(&stage->templeTilemap);
    DESTROY_TILEMAPS(jungleTilemaps, 3);
    DestructImageBuffer(&stage->blankImage);
    DestructImageBuffer(&stage->templeImage);
    __cxa_vec_cleanup(stage->jungleImages, 3, sizeof(CanvasSurface), DestructImageBuffer);
    DestructMicrogameRuntimeSceneBase(stage, gMonaStageBaseVtables);
    return stage;
}
