/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseMakerResources ov012_021e18f4_usa_embedded_dispatch
#define ReleaseImageBuffer target_01ff8364
#define ReleaseTileBuffer target_02008dec
#define FreeHeapLocked target_0200274c
#define gMessageBank target_021a2760
#define FreeResourceSlot target_0200c390
#define DestroySceneWidgetResources target_02035ad4
#define ReleaseKeyboardSprites target_0203b2e8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/microgame_maker.h"

extern s32 gMessageBank;
extern "C" void ReleaseImageBuffer(CanvasSurface *);
extern "C" void FreeHeapLocked(void *);
extern "C" void ReleaseTileBuffer(MakerTilemap *);
extern "C" void FreeResourceSlot(M2C_UNK *, s32);
extern "C" void DestroySceneWidgetResources(void);
extern "C" void ReleaseKeyboardSprites(Keyboard *);

/* The scene control's virtual functions; slot 9 releases the controls
 * attached to it. */
struct CallTable9 { virtual int method0(); virtual int method1(); virtual int method2(); virtual int method3(); virtual int method4(); virtual int method5(); virtual int method6(); virtual int method7(); virtual int method8(); virtual int method9(); };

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
    } while (i < 4);
    ReleaseImageBuffer(&scene->promptImage);
    ReleaseImageBuffer(&scene->backgroundPicture);
    ReleaseImageBuffer(&scene->scenePicture);
    ReleaseImageBuffer(&scene->smallBackgroundPicture);
    ReleaseImageBuffer(&scene->smallScenePicture);
    ReleaseImageBuffer(&scene->image2640);
    ReleaseImageBuffer(&scene->commandImage);
    ReleaseTileBuffer(&scene->frameTiles);
    j = 0;
    do {
        ReleaseTileBuffer(&scene->tabTilemaps[j]);
        j += 1;
    } while (j < 4);
    ReleaseTileBuffer(&scene->tilemap27D0);
    ReleaseTileBuffer(&scene->promptTiles);
    ReleaseTileBuffer(&scene->errorPromptTiles);
    ReleaseTileBuffer(&scene->spendTiles);
    ReleaseTileBuffer(&scene->refundTiles);
    ((CallTable9 *)&scene->base.control)->method9();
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
    FreeResourceSlot((M2C_UNK *) &gMessageBank, MAKER_MESSAGE_BANK_A);
    FreeResourceSlot((M2C_UNK *) &gMessageBank, MAKER_MESSAGE_BANK_B);
}
