/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfigureRecordMenuActions ov002_021e97e8_usa_ConfigureRecordMenuActions
#define SetAnimationActive target_0200ee2c
#define gNoCallback target_020bfc00
#define SetControlVisibility target_0200ea20
#define SetSelectedEntryPanelCallback target_021e5c04
#define IsValidArchiveHeader target_0202da58
#define SetMenuEntryAnimationState target_021eb1ec
#define SetMenuPanelControlsVisibility target_021e751c
#define SetWidgetListVisibility target_020116a4
#define LayoutKeyboardTextControls target_020422a8
#define ActivateButtonAndPlaySound target_02037bd4
#define ShowSelectedMenuMessage target_021e2c58
#define SetMenuSecondaryActionButtons target_021e9fe4
#define SetMenuActionButtons target_021e9c2c
#define RefreshRecordMenuActions target_021e2e2c
#define SeekControlAnimationToEnd target_0200e360
#define SetControlCallback_021e6574 target_021e6574
#define RefreshMenuEntryAndChildren target_021ea6d4
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
struct MenuFlags {
  u8 other : 7, selected : 1;
};
struct Scene {
  u8 prefix[0x2dc52];
  MenuFlags flags;
};
extern "C" {
extern MemberCallbackRecord gNoCallback;
extern u8 target_021a5d24[];
extern int target_021a2c04, target_021a2be0, target_021a2c60;
int IsValidArchiveHeader(u8 *);
void SetMenuEntryAnimationState(u8 *, int, int), SetMenuPanelControlsVisibility(u8 *),
    SetControlVisibility(u8 *, int), SetWidgetListVisibility(u8 *, int),
    LayoutKeyboardTextControls(u8 *, int), ActivateButtonAndPlaySound(u8 *, u8 *, int, int, int),
    ShowSelectedMenuMessage(u8 *, int),
    SetMenuSecondaryActionButtons(u8 *, int, int, MemberCallbackRecord),
    SetMenuActionButtons(u8 *, int, int, MemberCallbackRecord),
    RefreshRecordMenuActions(u8 *, u8 *), SetAnimationActive(u8 *, int),
    SeekControlAnimationToEnd(u8 *), SetControlCallback_021e6574(u8 *), SetSelectedEntryPanelCallback(u8 *, int),
    RefreshMenuEntryAndChildren(u8 *, u8 *);
}

extern "C" void
ConfigureRecordMenuActions(u8 *scene, int reset, int setup) {
  if (reset) {
    SetMenuEntryAnimationState(scene, 1, 1);
    SetMenuPanelControlsVisibility(scene);
    SetControlVisibility(scene + 0xfebc, 1);
    SetWidgetListVisibility(scene + 0xfebc, 1);
    SetControlVisibility(scene + 0x18128, 1);
    scene[0x18148] &= ~128;
    LayoutKeyboardTextControls(scene + 0x12854, target_021a2c04);
    ActivateButtonAndPlaySound(scene, scene + 0xff94, target_021a2be0, target_021a2c04, 0);
    ShowSelectedMenuMessage(scene, 0);
  }
  if (setup) {
    if (!target_021a2c60)
      SetMenuSecondaryActionButtons(scene, 1, 4, gNoCallback);
    else {
      SetMenuActionButtons(scene, 1, 4, gNoCallback);
      RefreshRecordMenuActions(scene, scene + 0x18128);
    }
    SetAnimationActive(scene + 0x10104, 0);
    SeekControlAnimationToEnd(scene + 0x10104);
  }
  if ((int)target_021a5d24 && IsValidArchiveHeader(target_021a5d24)) {
    if (!((Scene *)scene)->flags.selected)
      SetControlCallback_021e6574(scene);
    else
      SetSelectedEntryPanelCallback(scene, 1);
  } else {
    SetSelectedEntryPanelCallback(scene, 0);
    SetAnimationActive(scene + 0x10c2c, 0);
    SetAnimationActive(scene + 0x10d9c, 0);
    SetAnimationActive(scene + 0x10f0c, 0);
    if (target_021a2c60 == 2)
      SetAnimationActive(scene + 0x10874, 0);
  }
  scene[0x10c4c] |= 128;
  scene[0x10dbc] |= 128;
  scene[0x10f2c] |= 128;
  if (target_021a2c60 == 2)
    scene[0x10894] |= 128;
  SetAnimationActive(scene + 0x10104, 0);
  if (setup)
    RefreshMenuEntryAndChildren(scene,
                    target_021a2c60 == 0 ? scene + 0x109e4 : scene + 0x1062c);
}
