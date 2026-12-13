/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateMenuCursorSelection ov002_021e1c28_usa_UpdateMenuCursorSelection
#define gKeyInput target_020c975c
#define SetControlVisibility target_0200ea20
#define ActivateMenuCursorSelection target_021e1b58
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/shop.h"

/* Bits of the message window's byte at +0xCC (0x24B4 in the scene); the
 * same layout serves for a control's flags (bit 3 MENU_CONTROL_VISIBLE). */
struct Flags {
  u8 low : 2, selected : 1, enabled : 1, other : 4;
};
extern "C" {
extern u8 gKeyInput[];
void SetControlVisibility(void *, int);
void ActivateMenuCursorSelection(ShopScene *, u8 *);
}

/* Step (SHOP_STEP_UPDATE_CURSOR) of the home cursor widget while it is
 * visible: shows sprites17900[1] while the message window is selected or
 * has the focus, and activates the cursor when button A (bit 0 of the
 * pressed keys, read only while gKeyInput + 0x78 is set) is pressed. */
extern "C" void UpdateMenuCursorSelection(ShopScene *scene,
                                                             u8 *widget) {
  if (!((Flags *)(widget + 32))->enabled)
    return;
  Flags *f = (Flags *)(scene->base.messageWindow + 0xcc);
  SetControlVisibility(&scene->sprites17900[1], (f->enabled || f->selected) ? 1 : 0);
  if ((gKeyInput[120] ? *(int *)(gKeyInput + 4) : 0) & 1)
    ActivateMenuCursorSelection(scene, widget);
}
