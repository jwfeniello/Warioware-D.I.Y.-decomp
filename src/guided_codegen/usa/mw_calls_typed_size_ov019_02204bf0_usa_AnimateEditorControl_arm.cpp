/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AnimateEditorControl ov019_02204bf0_usa_AnimateEditorControl
#define StartWidgetMotion target_0200d78c
#define SnapWidgetToAbsolutePosition target_0200ef04
#define UpdateAnimationTimer target_0200d814
#define SetControlVisibility target_0200ea20
/* NAMES END */
#include "src/guided_codegen/usa/ov019_editor_panel.h"
extern "C" {
void SnapWidgetToAbsolutePosition(u8 *);
void UpdateAnimationTimer(u8 *);
void StartWidgetMotion(u8 *, int, int, int, int, int, int);
}
extern "C" void AnimateEditorControl(u8 *editor) {
  SetControlVisibility(editor + 0xecd8, 1);
  SnapWidgetToAbsolutePosition(editor + 0xecd8);
  editor[0xed04] &= ~1;
  UpdateAnimationTimer(editor + 0xecfc);
  StartWidgetMotion(editor + 0xecfc, 0, -1, -12, -192, 0, 0);
  StartWidgetMotion(editor + 0xecfc, 20, -1, -12, -192, 4, 1);
  StartWidgetMotion(editor + 0xecfc, 28, -1, -12, 0, 0, 1);
  {
    MemberCallbackRecord p = {target_0220b5e0[68].functionAddress,
                              target_0220b5e0[68].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(editor + 0xed34) = p;
  }
}
