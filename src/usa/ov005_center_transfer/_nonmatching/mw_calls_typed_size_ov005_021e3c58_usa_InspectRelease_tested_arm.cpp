/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FreeCenterScreen ov005_021e3c58_usa_InspectRelease
#define ReleaseTilemapCells target_02008dec
#define ReleaseImageBuffer target_01ff8364
#define gMessageBank target_021a2760
#define gCenterSteps2 target_02205fa0
#define DestroySceneWidgetResources target_02035ad4
#define FreeHeapLocked target_0200274c
#define FreeMessageBank target_0200c390
#define ReleaseShelf target_0203dc58
#define ReplaceCenterKeyboard target_021e3c24
#define FreeCenterSprites target_021e3e18
#define StopPackThread target_02203438
/* NAMES END */
#include "wwdiy/center.h"
/* The controls' virtual functions: 9 releases what is attached to it, 20
 * (CCase) frees its images. */
struct ReleasableControl {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void release();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void clear();
};
extern "C" {
extern unsigned char gMessageBank[];
extern unsigned char gCenterSteps2[];
void DestroySceneWidgetResources(CenterScene *), ReleaseImageBuffer(void *), ReleaseTilemapCells(void *),
    FreeHeapLocked(void *), FreeMessageBank(unsigned char *bank, int index);
void ReleaseShelf(Shelf *), ReplaceCenterKeyboard(Keyboard **holder, int keyboard),
    FreeCenterSprites(CenterScene *), StopPackThread(CenterScene *);
}
struct Tilemap20 {
    unsigned char data[20];
};
typedef void (Tilemap20::*Method)();
/* The member ReleaseTilemapCells, which the compiler put into the pool of
 * constants the step table lies in. */
#define RELEASE_TILE_BUFFER (*(Method *)(gCenterSteps2 + 0x220))

/* Frees everything LoadCenterScreen loaded: tilemaps, shelf, keyboard, text
 * images, case, sprites and message bank 7, and ends a running Wi-Fi
 * transfer. Also run first by LoadCenterScreen itself. */
extern "C" void FreeCenterScreen(CenterScene *scene) {
    DestroySceneWidgetResources(scene);
    for (int i = 0; i < 4; i++)
        ReleaseTilemapCells((unsigned char *)scene->roomScreens + 20 * i);
    Tilemap20 *screen = (Tilemap20 *)scene->screens;
    /* only the first four of the 26 */
    Tilemap20 *last = (Tilemap20 *)((unsigned char *)scene + 0x2891c);
    Method first = RELEASE_TILE_BUFFER;
    Method method = first;
    while (screen != last) {
        (screen->*method)();
        ++screen;
    }
    ReleaseTilemapCells(&scene->frameMine);
    ReleaseTilemapCells(&scene->frameOther);
    ReleaseTilemapCells(&scene->catalogMine0);
    ReleaseTilemapCells(&scene->catalogOther);
    ReleaseTilemapCells(&scene->catalogMine1);
    ReleaseTilemapCells(&scene->titleScreen);
    ReleaseTilemapCells(&scene->baseWindow1);
    ReleaseTilemapCells(&scene->baseWindow2);
    ReleaseTilemapCells(&scene->buffer28B74);
    ReleaseShelf(&scene->shelf);
    ReplaceCenterKeyboard(&scene->keyboard, 0);
    ReleaseImageBuffer(&scene->text28B88);
    ReleaseImageBuffer(&scene->text28BD8);
    ReleaseImageBuffer(&scene->text28C28);
    ReleaseImageBuffer(&scene->text28C78);
    ((ReleasableControl *)&scene->packageCase)->clear();
    ((ReleasableControl *)&scene->base.control)->release();
    FreeCenterSprites(scene);
    if (scene->sortTable) {
        FreeHeapLocked(scene->sortTable);
        scene->sortTable = 0;
    }
    FreeMessageBank(gMessageBank, 7);
    StopPackThread(scene);
}
