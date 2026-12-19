/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseMakerResources ov012_021e18f4_usa_embedded_dispatch
#define ReleaseImageBuffer target_01ff8364
#define ReleaseTilemapCells target_02008dec
#define FreeHeapLocked target_0200274c
#define gMessageBank target_021a2760
#define FreeMessageBank target_0200c390
#define DestroySceneWidgetResources target_02035ad4
#define ReleaseKeyboardSprites target_0203b2e8
/* NAMES END */
typedef int s32;
#include "wwdiy/microgame_maker.h"

extern s32 gMessageBank;
extern "C" void ReleaseImageBuffer(CanvasSurface *);
extern "C" void FreeHeapLocked(void *);
extern "C" void ReleaseTilemapCells(MakerTilemap *);
extern "C" void FreeMessageBank(s32 *, s32);
extern "C" void DestroySceneWidgetResources(void);
extern "C" void ReleaseKeyboardSprites(Keyboard *);

/* The scene control's virtual functions; slot 9 releases the controls
 * attached to it. */
struct CallTable9 {
    virtual int method0();
    virtual int method1();
    virtual int method2();
    virtual int method3();
    virtual int method4();
    virtual int method5();
    virtual int method6();
    virtual int method7();
    virtual int method8();
    virtual int releaseChildren();
};

/* Message banks 10 and 11, loaded for the hub. */
#define MAKER_MESSAGE_BANK_A 0xA
#define MAKER_MESSAGE_BANK_B 0xB

/* Releases what the hub loaded: the base's sprites
 * (DestroySceneWidgetResources), the pixels of the canvases and the
 * tilemaps, the controls attached to the scene's control, the sprite and
 * font files, the text editor's buffers and message banks 10 and 11. */
extern "C" void ReleaseMakerResources(MicrogameMaker *scene) {
    s32 i;
    s32 j;

    DestroySceneWidgetResources();
    i = 0;
    do {
        ReleaseImageBuffer(&scene->animationFrames[i]);
        i += 1;
    } while (i < MAKER_ANIMATIONS);
    ReleaseImageBuffer(&scene->promptImage);
    ReleaseImageBuffer(&scene->backgroundPicture);
    ReleaseImageBuffer(&scene->scenePicture);
    ReleaseImageBuffer(&scene->smallBackgroundPicture);
    ReleaseImageBuffer(&scene->smallScenePicture);
    ReleaseImageBuffer(&scene->image2640);
    ReleaseImageBuffer(&scene->commandImage);
    ReleaseTilemapCells(&scene->frameTiles);
    j = 0;
    do {
        ReleaseTilemapCells(&scene->tabTilemaps[j]);
        j += 1;
    } while (j < MAKER_TABS);
    ReleaseTilemapCells(&scene->tilemap27D0);
    ReleaseTilemapCells(&scene->promptTiles);
    ReleaseTilemapCells(&scene->errorPromptTiles);
    ReleaseTilemapCells(&scene->spendTiles);
    ReleaseTilemapCells(&scene->refundTiles);
    ((CallTable9 *)&scene->base.control)->releaseChildren();
    if (scene->paletteFile != 0) {
        FreeHeapLocked(scene->paletteFile);
        scene->paletteFile = 0;
    }
    if (scene->textureFile != 0) {
        FreeHeapLocked(scene->textureFile);
        scene->textureFile = 0;
    }
    if (scene->fontFile != 0) {
        FreeHeapLocked(scene->fontFile);
        scene->fontFile = 0;
    }
    ReleaseKeyboardSprites(&scene->textEditor);
    FreeMessageBank((s32 *)&gMessageBank, MAKER_MESSAGE_BANK_A);
    FreeMessageBank((s32 *)&gMessageBank, MAKER_MESSAGE_BANK_B);
}
