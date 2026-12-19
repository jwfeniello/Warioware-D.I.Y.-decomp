/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadCase main_02040ad0_usa_m2cvirtual
#define InitCanvasSurface target_01ff82f0
#define gCaseFiles target_020b803c
#define LoadCanvasCharFileWithFormat target_01ff8540
#define SetRomDirectory target_0200136c
#define LoadScreenTilemap target_02009380
#define str_Menu_Shop_020c20f0 target_020c20f0
#define LoadCasePalette target_02040c04
#define LoadCaseTilemap target_02040c48
/* NAMES END */
#include "wwdiy/menu_ui.h"

/* CCase's virtual methods up to slot 20, Release (ReleaseCase). */
struct CaseMethods {
    virtual void reserved_0();
    virtual void reserved_1();
    virtual void reserved_2();
    virtual void reserved_3();
    virtual void reserved_4();
    virtual void reserved_5();
    virtual void reserved_6();
    virtual void reserved_7();
    virtual void reserved_8();
    virtual void reserved_9();
    virtual void reserved_10();
    virtual void reserved_11();
    virtual void reserved_12();
    virtual void reserved_13();
    virtual void reserved_14();
    virtual void reserved_15();
    virtual void reserved_16();
    virtual void reserved_17();
    virtual void reserved_18();
    virtual void reserved_19();
    virtual int release(...);
};
extern "C" int InitCanvasSurface(...);
extern "C" int LoadCanvasCharFileWithFormat(...);
extern "C" int SetRomDirectory(...);
extern "C" int LoadScreenTilemap(...);
/* The case's file table: [0] the back's tilemap (ShopGraph.NSCR), [3] the
 * characters of chartBackground (ShopBGraph.NCGR), which the chart is drawn on. */
extern "C" int gCaseFiles[];
/* The folder of these files, Menu/Shop. */
extern "C" int str_Menu_Shop_020c20f0;
extern "C" void LoadCasePalette(...);
extern "C" void LoadCaseTilemap(...);

/* Load (CCase virtual slot 19): releases what was loaded, makes the case
 * its own receiver, sets up the three drawn images (16 x 3, 12 x 8 and
 * 18 x 10 tiles), loads chartBackground's characters, the palette and the
 * kind's tilemap, and the second layout's tilemap. */
extern "C" void LoadCase(CreationCase *box) {
    ((CaseMethods *)(box))->release();
    box->list.receiver = box;
    SetRomDirectory(&str_Menu_Shop_020c20f0);
    InitCanvasSurface(&box->titleImage, 0x10, 3);
    InitCanvasSurface(&box->image110, 0xC, 8);
    InitCanvasSurface(&box->image138, 0x12, 0xA);
    LoadCanvasCharFileWithFormat(&box->chartBackground, gCaseFiles[3], 0, 0);
    LoadCasePalette(box);
    LoadCaseTilemap(box);
    LoadScreenTilemap(&box->tilemap19C, gCaseFiles[0], 0, 0);
    box->loaded = 1;
}
