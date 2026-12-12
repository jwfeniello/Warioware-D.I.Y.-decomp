/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AnimateEditorControl ov019_02204bf0_usa_AnimateEditorControl
#define StartWidgetMotion target_0200d78c
#define SetControlVisibility target_0200ea20
#define SnapWidgetToAbsolutePosition target_0200ef04
#define UpdateAnimationTimer target_0200d814
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
extern "C" {
extern MemberCallbackRecord target_0220b5e0[];  /* the editor's member callbacks */
void SetControlVisibility(EditorPanel *, int visible);
void SnapWidgetToAbsolutePosition(EditorPanel *);
void UpdateAnimationTimer(unsigned char *motion);
/* As StartWidgetMotionDefault (a key frame: at frame `time` the control is
 * at (x, y)) with one more argument. */
void StartWidgetMotion(unsigned char *motion, int time, int, int x, int y, int, int);
}
/* A callback taken from the table is made a member of the scene control
 * at 0x38: its this adjustment is stored doubled (112 = 2 x 0x38). */
#define THIS_ADJUSTMENT 112
#define PANEL_ECD8_UPDATE_CALLBACK 68

/* Shows panelECD8, stops it taking touches and slides it from (-12, -192)
 * down to (-12, 0) between frames 20 and 28, with onUpdate callback 68. */
extern "C" void AnimateEditorControl(MicrogameEditor *editor) {
  SetControlVisibility(&editor->panelECD8, 1);
  SnapWidgetToAbsolutePosition(&editor->panelECD8);
  editor->panelECD8.inputFlags &= ~CONTROL_ENABLED;
  UpdateAnimationTimer(editor->panelECD8.animation);
  StartWidgetMotion(editor->panelECD8.animation, 0, -1, -12, -192, 0, 0);
  StartWidgetMotion(editor->panelECD8.animation, 20, -1, -12, -192, 4, 1);
  StartWidgetMotion(editor->panelECD8.animation, 28, -1, -12, 0, 0, 1);
  {
    MemberCallbackRecord p = {
        target_0220b5e0[PANEL_ECD8_UPDATE_CALLBACK].functionAddress,
        target_0220b5e0[PANEL_ECD8_UPDATE_CALLBACK].encodedThisAdjustment - THIS_ADJUSTMENT};
    *(MemberCallbackRecord *)&editor->panelECD8.onUpdate = p;
  }
}
