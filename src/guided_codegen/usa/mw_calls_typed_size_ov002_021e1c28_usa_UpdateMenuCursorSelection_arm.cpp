/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateMenuCursorSelection ov002_021e1c28_usa_UpdateMenuCursorSelection
#define SetControlVisibility target_0200ea20
#define ActivateMenuCursorSelection target_021e1b58
#define SetAnimationActive target_0200ee2c
#define PlaySoundEffect target_02005ba4
#define ShowMenuNotificationAndSetPos target_021e1cac
#define SetMenuControlsVisibility target_020463c0
#define IsMenuCursorSelectable target_021e7700
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;

struct Flags {
  u8 low : 2, selected : 1, enabled : 1, other : 4;
};
extern "C" {
extern MemberCallbackRecord target_020bfc00, target_021ef7c0[];
void SetAnimationActive(u8 *, int), SetControlVisibility(u8 *, int),
    PlaySoundEffect(u8 *, int), ShowMenuNotificationAndSetPos(u8 *, u8 *),
    SetMenuControlsVisibility(u8 *, int, int, int);
int IsMenuCursorSelectable(u8 *);
}
extern "C" {
extern u8 target_020c975c[];
void ActivateMenuCursorSelection(u8 *, u8 *);
}

extern "C" void UpdateMenuCursorSelection(u8 *scene,
                                                             u8 *widget) {
  if (!((Flags *)(widget + 32))->enabled)
    return;
  Flags *f = (Flags *)(scene + 0x24b4);
  SetControlVisibility(scene + 0x17a70, (f->enabled || f->selected) ? 1 : 0);
  if ((target_020c975c[120] ? *(int *)(target_020c975c + 4) : 0) & 1)
    ActivateMenuCursorSelection(scene, widget);
}
