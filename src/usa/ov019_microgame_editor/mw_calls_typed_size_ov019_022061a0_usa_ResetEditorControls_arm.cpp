/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StopEditorExample ov019_022061a0_usa_ResetEditorControls
#define SetControlVisibility target_0200ea20
#define gMicrogameEditorCallbacks target_0220b5e0
#define DrawEditorExampleCaption target_021f19e4
#define LoadEditorPromptTilemap_021f7b18 target_021f7b18
/* NAMES END */
#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
extern "C" {
extern MemberCallbackRecord gMicrogameEditorCallbacks[];  /* the editor's member callbacks */
void SetControlVisibility(EditorControl *, int visible);
void DrawEditorExampleCaption(MicrogameEditor *, int count);
void LoadEditorPromptTilemap_021f7b18(MicrogameEditor *, int);
}
/* A callback taken from the table is made a member of the scene control
 * at 0x38: its this adjustment is stored doubled (112 = 2 x 0x38). */
#define THIS_ADJUSTMENT 112
#define EXAMPLE_IDLE_CALLBACK 59

/* Stops the example: `example` becomes -1, examplePanel's time restarts
 * with onUpdate callback 59, the five exampleControls are hidden and the
 * caption is cleared (DrawEditorExampleCaption with 0 characters). */
extern "C" void StopEditorExample(MicrogameEditor *editor) {
  editor->example = -1;
  editor->examplePanel.time = 0;
  {
    MemberCallbackRecord p = {
        gMicrogameEditorCallbacks[EXAMPLE_IDLE_CALLBACK].functionAddress,
        gMicrogameEditorCallbacks[EXAMPLE_IDLE_CALLBACK].encodedThisAdjustment - THIS_ADJUSTMENT};
    *(MemberCallbackRecord *)&editor->examplePanel.onUpdate = p;
  }
  SetControlVisibility(&editor->exampleControls[0], 0);
  SetControlVisibility(&editor->exampleControls[1], 0);
  SetControlVisibility(&editor->exampleControls[2], 0);
  SetControlVisibility(&editor->exampleControls[3], 0);
  SetControlVisibility(&editor->exampleControls[4], 0);
  DrawEditorExampleCaption(editor, 0);
  LoadEditorPromptTilemap_021f7b18(editor, 0);
}
