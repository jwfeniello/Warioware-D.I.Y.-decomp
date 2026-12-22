#include "wwdiy/menu_ui.h"
#include "wwdiy/decls/itcm.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_display.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/main_system.h"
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

/* Deleting destructor of a case (CCase, vtable slot 1): releases its resources (slot 20), then destroys the members in
 * reverse order and the base list, and frees it. */
extern "C" CreationCase *DestructCaseDeleting(CreationCase *box)
{
  *(u32 *)box = ((u32)vtable_CCase);
  ((CaseMethods *)(box))->release();
  DestructTilemap(&box->tilemap19C);
  DestructTilemap(&box->tilemap);
  DestructImageBuffer(&box->chartBackground);
  DestructImageBuffer(&box->image138);
  DestructImageBuffer(&box->image110);
  DestructImageBuffer(&box->titleImage);
  DestructPalette(&box->palette);
  DestructDisplayContainerBase(box);
  OperatorDelete_02002878(box);
  return box;
}
