/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowFramePreviewPage ov019_02203dd0_usa_ActivateEditorPanel
#define SetControlVisibility target_0200ea20
#define gMicrogameEditorCallbacks target_0220b5e0
#define gNoCallback target_020bfc00
#define SetMicrogameObjectsVisible target_02034430
#define PositionEditorPanel_02204164 target_02204164
#define RefreshAnimationFrameControls target_021f9654
#define LoadEditorPanelBackground target_021f7abc
/* NAMES END */
#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
extern "C" {
extern MemberCallbackRecord gMicrogameEditorCallbacks[];  /* the editor's member callbacks */
extern MemberCallbackRecord gNoCallback;    /* the empty callback */
void SetControlVisibility(EditorPanel *, int visible),
    SetMicrogameObjectsVisible(EditorDisplay *, int visible),
    PositionEditorPanel_02204164(MicrogameEditor *, MemberCallbackRecord onFinish);
void RefreshAnimationFrameControls(MicrogameEditor *);
void LoadEditorPanelBackground(MicrogameEditor *);
}
/* A callback taken from the table is made a member of the scene control
 * at 0x38: its this adjustment is stored doubled (112 = 2 x 0x38). */
#define THIS_ADJUSTMENT 112
#define FRAME_PAGE_UPDATE_CALLBACK 33

/* Shows the frame page (panelFE28, the art and its frame buttons) in
 * previewPanel and hides the other pages and the objects of ruleDisplay;
 * refreshes the frame controls, slides previewPanel to y 0 with onUpdate
 * callback 33 and loads the page background. */
extern "C" void ShowFramePreviewPage(MicrogameEditor *editor) {
  SetMicrogameObjectsVisible(&editor->ruleDisplay, 0);
  SetControlVisibility(&editor->panelF370, 0);
  SetControlVisibility(&editor->panelF7E8, 0);
  SetControlVisibility(&editor->panelFE28, 1);
  SetControlVisibility(&editor->examplePanel, 0);
  SetControlVisibility(&editor->panel117F0, 0);
  RefreshAnimationFrameControls(editor);
  PositionEditorPanel_02204164(editor, gNoCallback);
  {
    MemberCallbackRecord p = {
        gMicrogameEditorCallbacks[FRAME_PAGE_UPDATE_CALLBACK].functionAddress,
        gMicrogameEditorCallbacks[FRAME_PAGE_UPDATE_CALLBACK].encodedThisAdjustment - THIS_ADJUSTMENT};
    *(MemberCallbackRecord *)&editor->previewPanel.onUpdate = p;
  }
  SetControlVisibility(&editor->previewPanel, 1);
  LoadEditorPanelBackground(editor);
}
