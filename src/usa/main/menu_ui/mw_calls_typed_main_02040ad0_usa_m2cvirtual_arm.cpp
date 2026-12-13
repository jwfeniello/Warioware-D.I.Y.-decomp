/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadCase main_02040ad0_usa_m2cvirtual
#define InitCanvasSurface target_01ff82f0
#define LoadTwoResources target_0200136c
#define LoadCanvasCharFileWithFormat target_01ff8540
#define LoadScreenTilemap target_02009380
#define LoadMenuScreenResource target_02040c04
#define LoadCaseTilemap target_02040c48
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;

/* CCase's virtual methods up to slot 20, Release (DestroySceneComponentBuffers). */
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
    virtual M2C_UNK release(...);
};
extern "C" M2C_UNK InitCanvasSurface(...);
extern "C" M2C_UNK LoadCanvasCharFileWithFormat(...);
extern "C" M2C_UNK LoadTwoResources(...);
extern "C" M2C_UNK LoadScreenTilemap(...);
/* The case's file table: [0] the second layout's tilemap, [3] the
 * characters of image160 (more entries not used here). */
extern "C" s32 target_020b803c[];
/* The case's resource group, loaded before its files (LoadTwoResources). */
extern "C" M2C_UNK target_020c20f0;
extern "C" void LoadMenuScreenResource(...);
extern "C" void LoadCaseTilemap(...);

/* Load (CCase virtual slot 19): releases what was loaded, makes the case
 * its own receiver, sets up the three drawn images (16 x 3, 12 x 8 and
 * 18 x 10 tiles), loads image160's characters, the palette and the
 * kind's tilemap, and the second layout's tilemap. */
extern "C" void LoadCase(CreationCase *box) {
    ((CaseMethods *)(box))->release();
    box->list.receiver = box;
    LoadTwoResources(&target_020c20f0);
    InitCanvasSurface(&box->titleImage, 0x10, 3);
    InitCanvasSurface(&box->image110, 0xC, 8);
    InitCanvasSurface(&box->image138, 0x12, 0xA);
    LoadCanvasCharFileWithFormat(&box->image160, target_020b803c[3], 0, 0);
    LoadMenuScreenResource(box);
    LoadCaseTilemap(box);
    LoadScreenTilemap(&box->tilemap19C, target_020b803c[0], 0, 0);
    box->loaded = 1;
}
