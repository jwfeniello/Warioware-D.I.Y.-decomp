/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseObjectMenuResources ov017_021f88f8_usa_embedded_dispatch
#define gMessageBank target_021a2760
#define ReleaseImageBuffer target_01ff8364
#define ReleaseTilemapCells target_02008dec
#define FreeMessageBank target_0200c390
#define FreeHeapLocked target_0200274c
#define DestroySceneWidgetResources target_02035ad4
#define ReleaseKeyboardSprites target_0203b2e8
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern u8 gMessageBank[];
extern "C" void ReleaseImageBuffer(GraphicsSurface *);
extern "C" void FreeHeapLocked(void *);
extern "C" void ReleaseTilemapCells(GraphicsImageC *);
extern "C" void FreeMessageBank(u8 *, s32);
extern "C" void DestroySceneWidgetResources(void);
extern "C" void ReleaseKeyboardSprites(GraphicsTextEditor *);

/* The vtable of the scene's control at 0x38; slot 9 releases
 * the controls attached to it. */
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
    virtual int releaseChildren(...);
};

/* Releases what the object screen loaded: the widget resources, tilemaps
 * 0, 1, 2 and 5, the heap blocks, the surfaces (promptImage twice, as the
 * retail code does), the name editor's buffers and message banks 0x10,
 * 0x11, 0xE and 0xF. */
extern "C" void ReleaseObjectMenuResources(GraphicsObjectMenu *menu) {
    s32 i;

    DestroySceneWidgetResources();
    ReleaseTilemapCells(&menu->tilemaps[0]);
    ReleaseTilemapCells(&menu->tilemaps[1]);
    ReleaseTilemapCells(&menu->tilemaps[2]);
    ReleaseTilemapCells(&menu->tilemaps[5]);
    ((CallTable9 *)&menu->vtable38)->releaseChildren();
    if (menu->heap24C8 != 0) {
        FreeHeapLocked(menu->heap24C8);
        menu->heap24C8 = 0;
    }
    if (menu->heap24CC != 0) {
        FreeHeapLocked(menu->heap24CC);
        menu->heap24CC = 0;
    }
    ReleaseImageBuffer(&menu->promptImage);
    i = 0;
    do {
        ReleaseImageBuffer(&menu->animationPreviews[i]);
        i += 1;
    } while (i < 4);
    ReleaseImageBuffer(&menu->images25A0[0]);
    ReleaseImageBuffer(&menu->promptImage);
    ReleaseKeyboardSprites(&menu->nameEditor);
    FreeMessageBank(gMessageBank, 0x10);
    FreeMessageBank(gMessageBank, 0x11);
    FreeMessageBank(gMessageBank, 0xE);
    FreeMessageBank(gMessageBank, 0xF);
}
