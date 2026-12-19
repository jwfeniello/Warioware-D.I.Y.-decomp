/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseShipScreenResources ov016_021e0340_usa_embedded_dispatch
#define FreeHeapLocked target_0200274c
#define gMessageBank target_021a2760
#define ReleaseImageBuffer target_01ff8364
#define ReleaseTilemapCells target_02008dec
#define FreeMessageBank target_0200c390
#define DestroySceneWidgetResources target_02035ad4
#define ReleaseKeyboardSprites target_0203b2e8
/* NAMES END */
#include "wwdiy/ship_screen.h"

extern "C" unsigned char gMessageBank[];
extern "C" void ReleaseImageBuffer(CanvasSurface *);
extern "C" void FreeHeapLocked(void *);
extern "C" void ReleaseTilemapCells(BgLayer *);
extern "C" void FreeMessageBank(unsigned char *, int);
extern "C" void DestroySceneWidgetResources(ShipScreen *);
extern "C" void ReleaseKeyboardSprites(Keyboard *);

/* The package case's and the control's virtual tables; slot 20 of the case
 * and slot 9 of the control release their resources. */
struct CallTable20 {
    virtual int method0();
    virtual int method1();
    virtual int method2();
    virtual int method3();
    virtual int method4();
    virtual int method5();
    virtual int method6();
    virtual int method7();
    virtual int method8();
    virtual int method9();
    virtual int method10();
    virtual int method11();
    virtual int method12();
    virtual int method13();
    virtual int method14();
    virtual int method15();
    virtual int method16();
    virtual int method17();
    virtual int method18();
    virtual int method19();
    virtual int releaseResources();
};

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

/* Frees what the setup loaded: the scene base's resources, the two
 * images, the tilemaps, the package case's and the control's resources,
 * the four sprite files, the keyboard's sprites and message banks 9 and
 * 0x1C. */
extern "C" void ReleaseShipScreenResources(ShipScreen *ship) {
    int i;

    DestroySceneWidgetResources(ship);
    ReleaseImageBuffer(&ship->windowImage);
    ReleaseImageBuffer(&ship->helpImage);
    i = 0;
    do {
        ReleaseTilemapCells(&ship->tilemaps[i]);
        i += 1;
    } while (i < SHIP_TILEMAPS);
    ReleaseTilemapCells(&ship->windowTilemap);
    ((CallTable20 *)&ship->packageCase)->releaseResources();
    ((CallTable9 *)&ship->base.control)->releaseChildren();
    if (ship->sprites[0].files[0] != 0) {
        FreeHeapLocked(ship->sprites[0].files[0]);
        ship->sprites[0].files[0] = 0;
    }
    if (ship->sprites[0].files[1] != 0) {
        FreeHeapLocked(ship->sprites[0].files[1]);
        ship->sprites[0].files[1] = 0;
    }
    if (ship->sprites[1].files[0] != 0) {
        FreeHeapLocked(ship->sprites[1].files[0]);
        ship->sprites[1].files[0] = 0;
    }
    if (ship->sprites[1].files[1] != 0) {
        FreeHeapLocked(ship->sprites[1].files[1]);
        ship->sprites[1].files[1] = 0;
    }
    ReleaseKeyboardSprites(&ship->keyboard);
    FreeMessageBank(gMessageBank, SHIP_BANK_TEXT);
    FreeMessageBank(gMessageBank, SHIP_BANK_LOCK);
}
