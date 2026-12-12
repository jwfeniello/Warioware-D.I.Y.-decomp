/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowSetupStagePreview ov019_02203a44_usa_ConfigureEditorCursor
#define SetControlVisibility target_0200ea20
#define SetEditorListControlsVisibility target_02034430
#define gNoCallback target_020bfc00
#define SetAllObjectsField target_02034460
#define StartEditorObjectMotionPreview target_021f908c
#define GetSpriteTileOffsetForEngine target_020168f8
#define LoadEditorCursorTilemap_021f7950 target_021f7950
#define PositionEditorPanel_02204164 target_02204164
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
extern "C" {
extern MemberCallbackRecord target_0220b5e0[];  /* the editor's member callbacks */
extern MemberCallbackRecord gNoCallback;    /* the empty callback */
void SetAllObjectsField(EditorDisplay *, int), StartEditorObjectMotionPreview(MicrogameEditor *),
    GetSpriteTileOffsetForEngine(unsigned char *tileGraphic),
    LoadEditorCursorTilemap_021f7950(MicrogameEditor *, int);
void SetControlVisibility(void *control, int visible),
    SetEditorListControlsVisibility(EditorDisplay *, int visible),
    PositionEditorPanel_02204164(MicrogameEditor *, MemberCallbackRecord onFinish);
}
#define STAGE_STEP_CALLBACK 88
#define AREA_STEP_CALLBACK 90

/* Callback `i` of the table as a member of the scene control at 0x38: its
 * this adjustment is stored doubled (112 = 2 x 0x38). */
static inline MemberCallbackRecord cursorCallback(int i) {
  MemberCallbackRecord p = target_0220b5e0[i];
  p.encodedThisAdjustment -= 112;
  return p;
}

/* Shows previewPanel with no page but the stage (ruleDisplay's objects,
 * hidden in states 51 and 52). In the area set-ups (states 9, 45, 51,
 * 52) the selected object is hidden until a motion preview is placed,
 * which is then started. Draws tileGraphics[1], loads the cursor tilemap,
 * slides previewPanel to y 0 and gives it onUpdate callback 90 in the area
 * states (and 22), 88 otherwise. */
extern "C" void ShowSetupStagePreview(MicrogameEditor *editor) {
  SetAllObjectsField(&editor->ruleDisplay, 0);
  SetEditorListControlsVisibility(&editor->ruleDisplay, 1);
  SetControlVisibility(&editor->panelF370, 0);
  SetControlVisibility(&editor->panelF7E8, 0);
  SetControlVisibility(&editor->panelFE28, 0);
  SetControlVisibility(&editor->examplePanel, 0);
  SetControlVisibility(&editor->panel117F0, 0);
  if (editor->state.current == 51 || editor->state.current == 52)
    SetEditorListControlsVisibility(&editor->ruleDisplay, 0);
  switch (editor->state.current) {
  case 9:
  case 45:
  case 51:
  case 52:
    if (!editor->motionPreview)
      SetControlVisibility(&editor->ruleDisplay.sprites[editor->object], 0);
    else
      StartEditorObjectMotionPreview(editor);
    break;
  }
  GetSpriteTileOffsetForEngine(editor->tileGraphics[1]);
  LoadEditorCursorTilemap_021f7950(editor, 0);
  PositionEditorPanel_02204164(editor, gNoCallback);
  switch (editor->state.current) {
  case 9:
  case 22:
  case 45:
  case 51:
  case 52:
    *(MemberCallbackRecord *)&editor->previewPanel.onUpdate = cursorCallback(AREA_STEP_CALLBACK);
    break;
  default:
    *(MemberCallbackRecord *)&editor->previewPanel.onUpdate = cursorCallback(STAGE_STEP_CALLBACK);
    break;
  }
  SetControlVisibility(&editor->previewPanel, 1);
}
