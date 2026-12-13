/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseShelf main_0203dc58_usa_cppvirtual
#define gSaveManager target_021a2d24
#define gSaveWorkBuffer target_021a5d24
#define FreeHeapLocked target_0200274c
#define CloseSceneFileAndWaitDevice target_0202c1a4
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned int u32;
typedef unsigned char u8;

/* The widget list's virtual methods up to slot 9, which releases the
 * attached controls. */
struct ShelfMethods {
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
extern "C" u8 gSaveManager[];
/* gSaveManager + 0x3000: SaveManager.workBuffers[0], where the shelf loads
 * the selected creation. */
extern "C" u8 gSaveWorkBuffer[];
extern "C" void FreeHeapLocked(...);
extern "C" void CloseSceneFileAndWaitDevice(...);

/* Releases a shelf: waits for the save manager's load into the work buffer
 * to end, releases the attached controls, and frees the shelf's copy of
 * the save record. */
extern "C" void ReleaseShelf(Shelf *shelf)
{
  CloseSceneFileAndWaitDevice((u8 *)((u32)gSaveManager),(u8 *)((u32)gSaveWorkBuffer));
  ((ShelfMethods *)(shelf))->releaseChildren();
  if (shelf->record == 0) {
    return;
  }
  FreeHeapLocked(shelf->record);
  shelf->record = 0;
  return;
}
