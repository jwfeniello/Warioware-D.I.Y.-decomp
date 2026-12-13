/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleMenuSlotZoomButton ov002_021e3768_usa_typed
#define SetControlVisibility target_0200ea20
#define StartMenuZoom target_021eb2c8
#define SetEntryAnimation target_02011960
#define ActivateButtonAndPlaySound target_02037bd4
#define StartSlotWidgetSlide target_021e59cc
#define ChangeView target_021e647c
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern void SetControlVisibility();
extern void SetEntryAnimation();
extern void ActivateButtonAndPlaySound();
extern void StartSlotWidgetSlide();
extern void ChangeView();
extern void StartMenuZoom();

/* gShopOption (data_021a2be0) read through its absolute address: this
 * build has no relocation for it, so it cannot be an extern. */
#define SHOP_OPTION (*(u32 *)0x21a2be0u)

/* Step 113, the press callback of actionButtons[1] in booth 3 (button set
 * 3): sets flags bit 2, clears flags2 bit 1 (panel page), resets
 * panelSprites[1], hides the category and option lists, starts the slot
 * transition, shows the controls of view 5 + gShopOption, zooms the main
 * screen in from 1.0 to 2.0 (StartMenuZoom(target 2.0, current 1.0),
 * mode 3: on the option) and presses `button`. */
void  HandleMenuSlotZoomButton(ShopScene *scene, int button)
{
  scene->flags |= SHOP_FLAG_04;
  scene->flags2 &= ~SHOP_FLAG2_PANEL_PAGE;
  SetEntryAnimation(&scene->panelSprites[1], 0, 0);
  SetControlVisibility(&scene->categoryList, 0);
  SetControlVisibility(&scene->optionList, 0);
  StartSlotWidgetSlide(scene, 0);
  ChangeView(scene, SHOP_OPTION + 5, 0);
  StartMenuZoom(scene, SHOP_ZOOM_2X, SHOP_ZOOM_1X, 3);
  ActivateButtonAndPlaySound((int)scene, (void *)button, 0, 1, 0);
}
