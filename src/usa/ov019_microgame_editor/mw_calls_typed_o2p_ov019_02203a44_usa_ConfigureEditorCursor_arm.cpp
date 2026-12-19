/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowSetupStagePreview ov019_02203a44_usa_ConfigureEditorCursor
#define SetControlVisibility target_0200ea20
#define SetMicrogameObjectsVisible target_02034430
#define gMicrogameEditorCallbacks target_0220b5e0
#define gNoCallback target_020bfc00
#define SetMicrogameObjectsPalette target_02034460
#define StartEditorObjectMotionPreview target_021f908c
#define QueueTileLayerUpload target_020168f8
#define LoadEditorCursorTilemap_021f7950 target_021f7950
#define PositionEditorPanel_02204164 target_02204164
/* NAMES END */
#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
extern "C" {
extern MemberCallbackRecord gMicrogameEditorCallbacks[];  /* the editor's member callbacks */
extern MemberCallbackRecord gNoCallback;    /* the empty callback */
void SetMicrogameObjectsPalette(EditorDisplay *, int), StartEditorObjectMotionPreview(MicrogameEditor *),
    QueueTileLayerUpload(unsigned char *tileGraphic),
    LoadEditorCursorTilemap_021f7950(MicrogameEditor *, int);
void SetControlVisibility(void *control, int visible),
    SetMicrogameObjectsVisible(EditorDisplay *, int visible),
    PositionEditorPanel_02204164(MicrogameEditor *, MemberCallbackRecord onFinish);
}
#define STAGE_STEP_CALLBACK 88
#define AREA_STEP_CALLBACK 90

/* Callback `i` of the table as a member of the scene control at 0x38: its
 * this adjustment is stored doubled (112 = 2 x 0x38). */
static inline MemberCallbackRecord cursorCallback(int i) {
  MemberCallbackRecord p = gMicrogameEditorCallbacks[i];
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
  SetMicrogameObjectsPalette(&editor->ruleDisplay, 0);
  SetMicrogameObjectsVisible(&editor->ruleDisplay, 1);
  SetControlVisibility(&editor->panelF370, 0);
  SetControlVisibility(&editor->panelF7E8, 0);
  SetControlVisibility(&editor->panelFE28, 0);
  SetControlVisibility(&editor->examplePanel, 0);
  SetControlVisibility(&editor->panel117F0, 0);
  if (editor->state.current == EDITOR_ROAM_AREA || editor->state.current == EDITOR_ROAM_SPEED)
    SetMicrogameObjectsVisible(&editor->ruleDisplay, 0);
  switch (editor->state.current) {
  case EDITOR_START_AREA:
  case EDITOR_JUMP_AREA:
  case EDITOR_ROAM_AREA:
  case EDITOR_ROAM_SPEED:
    if (!editor->motionPreview)
      SetControlVisibility(&editor->ruleDisplay.sprites[editor->object], 0);
    else
      StartEditorObjectMotionPreview(editor);
    break;
  }
  QueueTileLayerUpload(editor->tileGraphics[1]);
  LoadEditorCursorTilemap_021f7950(editor, 0);
  PositionEditorPanel_02204164(editor, gNoCallback);
  switch (editor->state.current) {
  case EDITOR_START_AREA:
  case EDITOR_CONTACT_AREA:
  case EDITOR_JUMP_AREA:
  case EDITOR_ROAM_AREA:
  case EDITOR_ROAM_SPEED:
    *(MemberCallbackRecord *)&editor->previewPanel.onUpdate = cursorCallback(AREA_STEP_CALLBACK);
    break;
  default:
    *(MemberCallbackRecord *)&editor->previewPanel.onUpdate = cursorCallback(STAGE_STEP_CALLBACK);
    break;
  }
  SetControlVisibility(&editor->previewPanel, 1);
}
