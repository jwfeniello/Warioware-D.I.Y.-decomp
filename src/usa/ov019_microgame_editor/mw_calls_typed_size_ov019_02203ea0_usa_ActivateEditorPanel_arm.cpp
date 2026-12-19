/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowExamplePage ov019_02203ea0_usa_ActivateEditorPanel
#define SetControlVisibility target_0200ea20
#define gMicrogameEditorCallbacks target_0220b5e0
#define DrawEditorExampleCaption target_021f19e4
#define gNoCallback target_020bfc00
#define SetMicrogameObjectsVisible target_02034430
#define PositionEditorPanel_02204164 target_02204164
#define InitCanvasSurface target_01ff82f0
#define FillCanvas target_01ff8398
#define QueueCanvasToVram target_01ff87cc
#define LoadEditorPromptTilemap_021f7b18 target_021f7b18
#define StartEditorExample target_021f9724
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
void InitCanvasSurface(CanvasSurface *, int widthTiles, int heightTiles);
void FillCanvas(CanvasSurface *, int);
void QueueCanvasToVram(CanvasSurface *, int target, int offset);
void DrawEditorExampleCaption(MicrogameEditor *, int count);
void LoadEditorPromptTilemap_021f7b18(MicrogameEditor *, int);
void StartEditorExample(MicrogameEditor *);
}
/* A callback taken from the table is made a member of the scene control
 * at 0x38: its this adjustment is stored doubled (112 = 2 x 0x38). */
#define THIS_ADJUSTMENT 112
#define EXAMPLE_UPDATE_CALLBACK 32
#define EXAMPLE_IMAGE 5  /* images[5] at 0x25C8 */

/* Shows the example page (examplePanel) in previewPanel and hides the other
 * pages and the objects of ruleDisplay; slides previewPanel to y 0 with
 * onUpdate callback 32, clears images[5] (24 x 16 tiles) and copies it to
 * VRAM (target 39), clears the caption (DrawEditorExampleCaption with 0
 * characters), then sets `example` to -1 and has 021f9724 start the
 * example of the picked option. */
extern "C" void ShowExamplePage(MicrogameEditor *editor) {
  SetMicrogameObjectsVisible(&editor->ruleDisplay, 0);
  SetControlVisibility(&editor->panelF370, 0);
  SetControlVisibility(&editor->panelF7E8, 0);
  SetControlVisibility(&editor->panelFE28, 0);
  SetControlVisibility(&editor->examplePanel, 1);
  SetControlVisibility(&editor->panel117F0, 0);
  PositionEditorPanel_02204164(editor, gNoCallback);
  {
    MemberCallbackRecord p = {
        gMicrogameEditorCallbacks[EXAMPLE_UPDATE_CALLBACK].functionAddress,
        gMicrogameEditorCallbacks[EXAMPLE_UPDATE_CALLBACK].encodedThisAdjustment - THIS_ADJUSTMENT};
    *(MemberCallbackRecord *)&editor->previewPanel.onUpdate = p;
  }
  SetControlVisibility(&editor->previewPanel, 1);
  InitCanvasSurface(EDITOR_IMAGE(editor, EXAMPLE_IMAGE), 24, 16);
  FillCanvas(EDITOR_IMAGE(editor, EXAMPLE_IMAGE), 1);
  QueueCanvasToVram(EDITOR_IMAGE(editor, EXAMPLE_IMAGE), 39, 32);
  DrawEditorExampleCaption(editor, 0);
  LoadEditorPromptTilemap_021f7b18(editor, 1);
  editor->example = -1;
  StartEditorExample(editor);
}
