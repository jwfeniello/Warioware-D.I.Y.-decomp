/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenEditorSpeedChoice ov019_02201d1c_usa_LoadEditorRegionMode
#define ReadRuleBits target_0202d690
#define ClampUnsigned_021e389c target_021e389c
#define ReadSignedRuleBits target_0202d6f8
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define PlaceDisplayObjectAt target_0200ef78
#define ShowSlidingEditorControl_022032e4 target_022032e4
#define DrawPromptTextLayer target_02038ca0
#define ResetEditorPanelControlVisibility target_021fc9c0
#define StartEditorObjectMotionPreview target_021f908c
#define ShowSetupStagePreview target_02203a44
#define ShowRulePreviewPage target_02203c30
#define DrawSpeedButtonLabels target_021f7084
#define LoadEditorRegionModeTilemap target_021f8464
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
extern "C" {
extern u8 gMessageBank[];
int ReadRuleBits(const void *bits, int start, int width), ClampUnsigned_021e389c(int, int, int),
    ReadSignedRuleBits(const void *bits, int start, int width), GetMessageString(u8 *, int);
void PlaceDisplayObjectAt(EditorControl *, EditorControl *),
    ShowSlidingEditorControl_022032e4(MicrogameEditor *, EditorPanel *, int reverse, int horizontal),
    DrawPromptTextLayer(MicrogameEditor *, u8 *image, int text),
    ResetEditorPanelControlVisibility(MicrogameEditor *);
void StartEditorObjectMotionPreview(MicrogameEditor *), ShowSetupStagePreview(MicrogameEditor *);
void ShowRulePreviewPage(MicrogameEditor *), DrawSpeedButtonLabels(MicrogameEditor *),
    LoadEditorRegionModeTilemap(MicrogameEditor *);
}

#define ACTION(editor) (&(editor)->editingRule.actions[(editor)->actionIndex])
#define SPEED_CURSOR speedButtons[5]
#define SPEED_TITLE 0x14006A

/* Opens the speed choice (speedPanel) of states 40, 52 and 55.
 * chosenSpeed starts at 2 for a new rule or changed action unless
 * `refresh` is set; otherwise it is read (0-4) from action bits 62-64
 * (state 40), 55-57 (52) or 32-41 (55). In state 52 the area is read from
 * action bits 15-54 (as in state 51) and motionPreview set. Slides the
 * panel in and puts the speed cursor on chosenSpeed's button. In state 52
 * the selected object of the preview gets motion 3, movement argument 0
 * from action bits 8-11 (0-3), argument 1 = 0 and speed chosenSpeed, and
 * the motion preview starts; states 40 and 55 activate the preview panel
 * instead. Draws the title prompt 0x14006A on images[1], the speed labels
 * and the panel tilemap. */
extern "C" void OpenEditorSpeedChoice(MicrogameEditor *editor, int refresh) {
  if (!refresh && (editor->newRule || editor->actionChanged))
    editor->chosenSpeed = 2;
  else {
    switch (editor->state.current) {
    case EDITOR_GO_SPEED:
      editor->chosenSpeed = ClampUnsigned_021e389c(
          ReadRuleBits(ACTION(editor), 62, 3), 0,
          4);
      break;
    case EDITOR_ROAM_SPEED:
      editor->chosenSpeed = ClampUnsigned_021e389c(
          ReadRuleBits(ACTION(editor), 55, 3), 0,
          4);
      break;
    case EDITOR_TARGET_SPEED:
      editor->chosenSpeed = ClampUnsigned_021e389c(
          ReadRuleBits(ACTION(editor), 32, 10), 0,
          4);
      break;
    }
  }
  if (editor->state.current == EDITOR_ROAM_SPEED) {
    editor->motionPreview = 1;
    editor->areaMoving = 0;
    editor->areaLeft =
        ReadSignedRuleBits(ACTION(editor), 15, 10);
    editor->areaTop =
        ReadSignedRuleBits(ACTION(editor), 25, 10);
    editor->areaRight =
        ReadSignedRuleBits(ACTION(editor), 35, 10);
    editor->areaBottom =
        ReadSignedRuleBits(ACTION(editor), 45, 10);
  }
  ShowSlidingEditorControl_022032e4(editor, &editor->speedPanel, refresh, 1);
  PlaceDisplayObjectAt(&editor->SPEED_CURSOR, &editor->speedButtons[editor->chosenSpeed]);
  if (editor->state.current == EDITOR_ROAM_SPEED) {
    editor->runtime.objects[editor->object].motion = 3;
    editor->runtime.objects[editor->object].movementArgs[0] = ClampUnsigned_021e389c(
        ReadRuleBits(ACTION(editor), 8, 4), 0, 3);
    editor->runtime.objects[editor->object].movementArgs[1] = 0;
    editor->runtime.objects[editor->object].speed =
        editor->chosenSpeed;
  }
  switch (editor->state.current) {
  case EDITOR_GO_SPEED:
  case EDITOR_TARGET_SPEED:
    ShowRulePreviewPage(editor);
    break;
  case EDITOR_ROAM_SPEED:
    StartEditorObjectMotionPreview(editor);
    ShowSetupStagePreview(editor);
    break;
  }
  DrawPromptTextLayer(editor, editor->images[1], GetMessageString(gMessageBank, SPEED_TITLE));
  ResetEditorPanelControlVisibility(editor);
  DrawSpeedButtonLabels(editor);
  LoadEditorRegionModeTilemap(editor);
}
