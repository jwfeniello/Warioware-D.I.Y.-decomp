/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructCaseBase main_02040a24_usa_cppvirtual
#define DestructImageBuffer target_01ff81fc
#define DestructTilemap target_02008c44
#define DestructPaletteResource target_0200794c
#define DestructDisplayContainerBase target_02011b80
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

/* CCase's virtual methods up to slot 20, Release
 * (DestroySceneComponentBuffers 0x02040b74); slot 19 is Load
 * (LoadKeyboardScreenResources 0x02040ad0). */
struct CaseMethods {
    virtual void method_0();
    virtual void method_1();
    virtual void method_2();
    virtual void method_3();
    virtual void method_4();
    virtual void method_5();
    virtual void method_6();
    virtual void method_7();
    virtual void method_8();
    virtual void method_9();
    virtual void method_10();
    virtual void method_11();
    virtual void method_12();
    virtual void method_13();
    virtual void method_14();
    virtual void method_15();
    virtual void method_16();
    virtual void method_17();
    virtual void method_18();
    virtual void load();
    virtual int release(...);
};
extern "C" void DestructPaletteResource(...);
extern "C" void DestructDisplayContainerBase(...);
extern "C" u8 target_020c209c[];      /* the vtable of CCase */
extern "C" void DestructImageBuffer(...);
extern "C" void DestructTilemap(...);

/* A second destructor of a case (CCase) with the code of 0x0204094c, probably the base-object one: releases its resources (slot 20), then destroys the members in
 * reverse order and the base list. */
extern "C" CreationCase *DestructCaseBase(CreationCase *box)
{
  *(u32 *)box = ((u32)target_020c209c);
  ((CaseMethods *)(box))->release();
  DestructTilemap(&box->tilemap19C);
  DestructTilemap(&box->tilemap);
  DestructImageBuffer(&box->image160);
  DestructImageBuffer(&box->image138);
  DestructImageBuffer(&box->image110);
  DestructImageBuffer(&box->titleImage);
  DestructPaletteResource(&box->palette);
  DestructDisplayContainerBase(box);
  return box;
}
