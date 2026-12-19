/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AnimateEditorControl ov019_02204bf0_usa_AnimateEditorControl
#define PushMotionKeyframe target_0200d78c
#define gMicrogameEditorCallbacks target_0220b5e0
#define SetControlVisibility target_0200ea20
#define MovePositionIntoMotion target_0200ef04
#define ClearMotion target_0200d814
/* NAMES END */
#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
extern "C" {
extern MemberCallbackRecord gMicrogameEditorCallbacks[];  /* the editor's member callbacks */
void SetControlVisibility(EditorPanel *, int visible);
void MovePositionIntoMotion(EditorPanel *);
void ClearMotion(unsigned char *motion);
/* As StartWidgetMotionDefault (a key frame: at frame `time` the control is
 * at (x, y)) with one more argument. */
void PushMotionKeyframe(unsigned char *motion, int time, int, int x, int y, int, int);
}
/* A callback taken from the table is made a member of the scene control
 * at 0x38: its this adjustment is stored doubled (112 = 2 x 0x38). */
#define THIS_ADJUSTMENT 112
#define PANEL_ECD8_UPDATE_CALLBACK 68

/* Shows panelECD8, stops it taking touches and slides it from (-12, -192)
 * down to (-12, 0) between frames 20 and 28, with onUpdate callback 68. */
extern "C" void AnimateEditorControl(MicrogameEditor *editor) {
  SetControlVisibility(&editor->panelECD8, 1);
  MovePositionIntoMotion(&editor->panelECD8);
  editor->panelECD8.inputFlags &= ~CONTROL_ENABLED;
  ClearMotion(editor->panelECD8.animation);
  PushMotionKeyframe(editor->panelECD8.animation, 0, -1, -12, -192, 0, 0);
  PushMotionKeyframe(editor->panelECD8.animation, 20, -1, -12, -192, 4, 1);
  PushMotionKeyframe(editor->panelECD8.animation, 28, -1, -12, 0, 0, 1);
  {
    MemberCallbackRecord p = {
        gMicrogameEditorCallbacks[PANEL_ECD8_UPDATE_CALLBACK].functionAddress,
        gMicrogameEditorCallbacks[PANEL_ECD8_UPDATE_CALLBACK].encodedThisAdjustment - THIS_ADJUSTMENT};
    *(MemberCallbackRecord *)&editor->panelECD8.onUpdate = p;
  }
}
