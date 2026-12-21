#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
extern "C" {
extern MemberCallbackRecord gMicrogameEditorCallbacks[];  /* the editor's member callbacks */
extern MemberCallbackRecord gNoCallback;    /* the empty callback */
void SetControlVisibility(EditorPanel *, int visible),
    SetMicrogameObjectsVisible(EditorDisplay *, int visible),
    PositionEditorPanel_02204164(MicrogameEditor *, MemberCallbackRecord onFinish);
void LoadEditorPanelTilemaps_021f7a04(MicrogameEditor *);
void StartEditorSwitchPreview(MicrogameEditor *);
}
/* A callback taken from the table is made a member of the scene control
 * at 0x38: its this adjustment is stored doubled (112 = 2 x 0x38). */
#define THIS_ADJUSTMENT 112
#define SWITCH_PREVIEW_UPDATE_CALLBACK 83

/* Hides every page of previewPanel and the objects of ruleDisplay, loads
 * the page tilemaps and starts the switch preview (StartEditorSwitchPreview,
 * which shows panelF7E8 itself), then slides previewPanel to y 0 with
 * onUpdate callback 83. Used by the switch settings (states 24, 56, 67). */
extern "C" void ShowSwitchPreviewPage(MicrogameEditor *editor) {
  SetMicrogameObjectsVisible(&editor->ruleDisplay, 0);
  SetControlVisibility(&editor->panelF370, 0);
  SetControlVisibility(&editor->panelF7E8, 0);
  SetControlVisibility(&editor->panelFE28, 0);
  SetControlVisibility(&editor->examplePanel, 0);
  SetControlVisibility(&editor->panel117F0, 0);
  LoadEditorPanelTilemaps_021f7a04(editor);
  StartEditorSwitchPreview(editor);
  PositionEditorPanel_02204164(editor, gNoCallback);
  {
    MemberCallbackRecord p = {
        gMicrogameEditorCallbacks[SWITCH_PREVIEW_UPDATE_CALLBACK].functionAddress,
        gMicrogameEditorCallbacks[SWITCH_PREVIEW_UPDATE_CALLBACK].encodedThisAdjustment - THIS_ADJUSTMENT};
    *(MemberCallbackRecord *)&editor->previewPanel.onUpdate = p;
  }
  SetControlVisibility(&editor->previewPanel, 1);
}
