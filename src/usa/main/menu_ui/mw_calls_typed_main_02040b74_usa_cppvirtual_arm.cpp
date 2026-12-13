/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseCase main_02040b74_usa_cppvirtual
#define ReleaseImageBuffer target_01ff8364
#define ReleaseTileBuffer target_02008dec
#define FreeDynamicBuffer target_020079c0
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned int u32;

/* The list's virtual methods up to slot 9, which releases the attached
 * controls. */
struct ListMethods {
    virtual void method_0();
    virtual void method_1();
    virtual void method_2();
    virtual void method_3();
    virtual void method_4();
    virtual void method_5();
    virtual void method_6();
    virtual void method_7();
    virtual void method_8();
    virtual int releaseChildren(...);
};
extern "C" void ReleaseImageBuffer(...);
extern "C" void FreeDynamicBuffer(...);
extern "C" void ReleaseTileBuffer(...);

/* Release (CCase virtual slot 20): clears `loaded`, frees the palette, the
 * four images and the two tilemaps, then releases the attached controls. */
extern "C" void ReleaseCase(CreationCase *box)

{
  box->loaded = 0;
  FreeDynamicBuffer(&box->palette);
  ReleaseImageBuffer(&box->titleImage);
  ReleaseImageBuffer(&box->image110);
  ReleaseImageBuffer(&box->image138);
  ReleaseImageBuffer(&box->image160);
  ReleaseTileBuffer(&box->tilemap);
  ReleaseTileBuffer(&box->tilemap19C);
  ((ListMethods *)(box))->releaseChildren();
  return;
}
