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
extern "C" s32 FreePalette(...);
extern "C" s32 ReleaseTilemapCells(...);
extern "C" s32 FreeMessageBank(...);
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
        ReleaseTilemapCells(&scene->lobbyTilemaps[i]);
        i += 1;
    } while (i < 5);
    i = 0;
    do {
        ReleaseTilemapCells(&scene->jobTilemaps[i]);
        i += 1;
    } while (i < 4);
    i = 0;
    do {
        ReleaseTilemapCells(&scene->classTilemaps[i]);
        i += 1;
    } while (i < 2);
    i = 0;
    do {
        ReleaseTilemapCells(&scene->lessonTilemaps[i]);
        i += 1;
    } while (i < 5);
    i = 0;
    do {
        ReleaseTilemapCells(&scene->stepTilemaps[i]);
        i += 1;
    } while (i < 4);
    i = 0;
    do {
        ReleaseTilemapCells(&scene->dojoTilemaps[i]);
        i += 1;
    } while (i < 2);
    i = 0;
    do {
        ReleaseTilemapCells(&scene->problemTilemaps[i]);
        i += 1;
    } while (i < 4);
    i = 0;
    do {
        ReleaseTilemapCells(&scene->tilemaps2E58[i]);
        i += 1;
    } while (i < 11);
    i = 0;
    do {
        ReleaseTilemapCells(&scene->hintTilemaps[i]);
        i += 1;
    } while (i < 2);
    i = 0;
    do {
        ReleaseTilemapCells(&scene->resultTilemaps[i]);
        i += 1;
    } while (i < 14);
    i = 0;
    do {
        ReleaseTilemapCells(&scene->tilemaps3074[i]);
        i += 1;
    } while (i < 4);
    ReleaseTilemapCells(&scene->windowTilemap1);
    ReleaseTilemapCells(&scene->windowTilemap2);
    FreePalette(scene->palettes[0]);
    FreePalette(scene->palettes[1]);
    FreePalette(scene->palettes[2]);
    ((ControlMethods *)(&scene->base.control))->releaseChildren();
    if (scene->spriteFiles.files[0] != 0) {
        FreeHeapLocked();
        scene->spriteFiles.files[0] = 0;
    }
    if (scene->spriteFiles.files[1] != 0) {
        FreeHeapLocked();
        scene->spriteFiles.files[1] = 0;
    }
    FreeMessageBank(&gMessageBank, COMPANY_MESSAGE_BANK);
}
