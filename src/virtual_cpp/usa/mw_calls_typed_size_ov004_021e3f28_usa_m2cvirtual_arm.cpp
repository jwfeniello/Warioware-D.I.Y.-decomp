/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseCompanySceneResources ov004_021e3f28_usa_m2cvirtual
#define ReleaseTileBuffer target_02008dec
#define FreeHeapLocked target_0200274c
#define FreeDynamicBuffer target_020079c0
#define ReleaseImageBuffer target_01ff8364
#define DestroySceneWidgetResources target_02035ad4
#define FreeResourceSlot target_0200c390
#define ReleaseKeyboardSprites target_0203b2e8
#define ReleaseCompanyLabels target_021de6b0
#define gMessageBank target_021a2760
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/company.h"

/* The control's virtual methods; slot 9 releases its children. */
struct ControlMethods {
    virtual void reserved_0();
    virtual void reserved_1();
    virtual void reserved_2();
    virtual void reserved_3();
    virtual void reserved_4();
    virtual void reserved_5();
    virtual void reserved_6();
    virtual void reserved_7();
    virtual void reserved_8();
    virtual s32 releaseChildren(...);
};
extern "C" s32 ReleaseImageBuffer(...);
extern "C" s32 FreeHeapLocked(...);
extern "C" s32 FreeDynamicBuffer(...);
extern "C" s32 ReleaseTileBuffer(...);
extern "C" s32 FreeResourceSlot(...);
extern "C" s32 DestroySceneWidgetResources(...);
extern "C" s32 ReleaseKeyboardSprites(...);
extern "C" s32 ReleaseCompanyLabels(...);
extern "C" s32 gMessageBank;

/* Frees what the scene loaded: the base's widget resources, the label
 * canvases, the keyboard's buffers, the job thumbnails, every tilemap,
 * the three palettes, the control's children (virtual slot 9), the sprite
 * files and message bank 8. DestroySceneWidgetResources and
 * FreeHeapLocked are called without arguments, as in the matched code:
 * the scene, and the file just tested, are still in r0. */
extern "C" void ReleaseCompanySceneResources(CompanyScene *scene) {
    s32 i;

    DestroySceneWidgetResources();
    ReleaseCompanyLabels(&scene->labels);
    ReleaseKeyboardSprites(&scene->keyboard);
    ReleaseImageBuffer(&scene->jobThumbnails);
    ReleaseImageBuffer(&scene->jobThumbnail);
    i = 0;
    do {
        ReleaseTileBuffer(&scene->lobbyTilemaps[i]);
        i += 1;
    } while (i < 5);
    i = 0;
    do {
        ReleaseTileBuffer(&scene->jobTilemaps[i]);
        i += 1;
    } while (i < 4);
    i = 0;
    do {
        ReleaseTileBuffer(&scene->classTilemaps[i]);
        i += 1;
    } while (i < 2);
    i = 0;
    do {
        ReleaseTileBuffer(&scene->lessonTilemaps[i]);
        i += 1;
    } while (i < 5);
    i = 0;
    do {
        ReleaseTileBuffer(&scene->stepTilemaps[i]);
        i += 1;
    } while (i < 4);
    i = 0;
    do {
        ReleaseTileBuffer(&scene->dojoTilemaps[i]);
        i += 1;
    } while (i < 2);
    i = 0;
    do {
        ReleaseTileBuffer(&scene->problemTilemaps[i]);
        i += 1;
    } while (i < 4);
    i = 0;
    do {
        ReleaseTileBuffer(&scene->tilemaps2E58[i]);
        i += 1;
    } while (i < 11);
    i = 0;
    do {
        ReleaseTileBuffer(&scene->hintTilemaps[i]);
        i += 1;
    } while (i < 2);
    i = 0;
    do {
        ReleaseTileBuffer(&scene->resultTilemaps[i]);
        i += 1;
    } while (i < 14);
    i = 0;
    do {
        ReleaseTileBuffer(&scene->tilemaps3074[i]);
        i += 1;
    } while (i < 4);
    ReleaseTileBuffer(&scene->windowTilemap1);
    ReleaseTileBuffer(&scene->windowTilemap2);
    FreeDynamicBuffer(scene->palettes[0]);
    FreeDynamicBuffer(scene->palettes[1]);
    FreeDynamicBuffer(scene->palettes[2]);
    ((ControlMethods *)(&scene->base.control))->releaseChildren();
    if (scene->spriteFiles.files[0] != 0) {
        FreeHeapLocked();
        scene->spriteFiles.files[0] = 0;
    }
    if (scene->spriteFiles.files[1] != 0) {
        FreeHeapLocked();
        scene->spriteFiles.files[1] = 0;
    }
    FreeResourceSlot(&gMessageBank, COMPANY_MESSAGE_BANK);
}
