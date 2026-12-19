/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadEditorRegionBounds ov019_02201284_usa_LoadEditorRegionBounds
#define ReadSignedRuleBits target_0202d6f8
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define DrawPromptTextLayer target_02038ca0
#define ShowSetupStagePreview target_02203a44
#define ReadRuleBits target_0202d690
#define ClampUnsigned_021e389c target_021e389c
#define ShowSlidingEditorControl_022032e4 target_022032e4
#define ResetEditorPanelControlVisibility target_021fc9c0
#define RestartMicrogameRuntime target_01ff9d5c
#define StartEditorObjectMotionPreview target_021f908c
#define UpdateRegionPopupButtons target_021fc8a0
#define QueueTileLayerUpload target_020168f8
#define LoadEditorRegionTilemap_021f81ac target_021f81ac
#define DrawEditorRegionPreviewBox target_022018bc
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
extern "C" {
extern u8 gMessageBank[];
int ReadRuleBits(const void *bits, int start, int width), ClampUnsigned_021e389c(int, int, int),
    ReadSignedRuleBits(const void *bits, int start, int width), GetMessageString(u8 *, int),
    /* Probably IsRuleItemLocked (renames file): 1 when the item may not be edited. */
    target_02206510(MicrogameEditor *, int object, int rule, int item);
void ShowSlidingEditorControl_022032e4(MicrogameEditor *, EditorPanel *, int reverse, int horizontal),
    DrawPromptTextLayer(MicrogameEditor *, u8 *image, int text),
    ResetEditorPanelControlVisibility(MicrogameEditor *);
void RestartMicrogameRuntime(MicrogameRuntime *), StartEditorObjectMotionPreview(MicrogameEditor *),
    ShowSetupStagePreview(MicrogameEditor *), UpdateRegionPopupButtons(MicrogameEditor *),
    QueueTileLayerUpload(u8 *tileGraphic), LoadEditorRegionTilemap_021f81ac(MicrogameEditor *, int),
    DrawEditorRegionPreviewBox(MicrogameEditor *);
}

#define ACTION(editor) (&(editor)->editingRule.actions[(editor)->actionIndex])
#define CONDITION(editor) (&(editor)->editingRule.conditions[(editor)->conditionIndex])

/* Opens the area set-up (areaPanel) of states 9, 22, 45 and 51. Makes
 * ruleDisplay the runtime's display and restarts the runtime. For a new
 * rule or changed action, unless `refresh` is set, no area is placed;
 * otherwise the area (left, top, right, bottom; signed 10-bit) is read
 * from action bits 17-56 (state 9), condition bits 10-49 (22), action bits
 * 22-61 (45) or 15-54 (51) and motionPreview set; other states place
 * none. Clears pad2B828, slides the panel in and makes areaControl cover
 * the screen (half size 128 x 96). In state 51 the selected object of the
 * preview gets motion 3, movement argument 0 from action bits 8-11 (0-3),
 * argument 1 = 0 and speed 2. States 9, 45 and 51 start the motion
 * preview. Draws the title prompt on images[1], the popup buttons, the
 * area tilemap and the area box, and gives areaControl CONTROL_BUSY when
 * the item is locked. */
extern "C" void LoadEditorRegionBounds(MicrogameEditor *editor, int refresh) {
  editor->runtime.display = (Display *)&editor->ruleDisplay;
  RestartMicrogameRuntime(&editor->runtime);
  if (!refresh && (editor->newRule || editor->actionChanged)) {
    editor->motionPreview = 0;
    editor->areaMoving = 0;
  } else {
    switch (editor->state.current) {
    case EDITOR_START_AREA:
      editor->motionPreview = 1;
      editor->areaMoving = 0;
      editor->areaLeft =
          ReadSignedRuleBits(ACTION(editor), 17, 10);
      editor->areaTop =
          ReadSignedRuleBits(ACTION(editor), 27, 10);
      editor->areaRight =
          ReadSignedRuleBits(ACTION(editor), 37, 10);
      editor->areaBottom =
          ReadSignedRuleBits(ACTION(editor), 47, 10);
      break;
    case EDITOR_CONTACT_AREA:
      editor->motionPreview = 1;
      editor->areaMoving = 0;
      editor->areaLeft =
          ReadSignedRuleBits(CONDITION(editor), 10, 10);
      editor->areaTop =
          ReadSignedRuleBits(CONDITION(editor), 20, 10);
      editor->areaRight =
          ReadSignedRuleBits(CONDITION(editor), 30, 10);
      editor->areaBottom =
          ReadSignedRuleBits(CONDITION(editor), 40, 10);
      break;
    case EDITOR_JUMP_AREA:
      editor->motionPreview = 1;
      editor->areaMoving = 0;
      editor->areaLeft =
          ReadSignedRuleBits(ACTION(editor), 22, 10);
      editor->areaTop =
          ReadSignedRuleBits(ACTION(editor), 32, 10);
      editor->areaRight =
          ReadSignedRuleBits(ACTION(editor), 42, 10);
      editor->areaBottom =
          ReadSignedRuleBits(ACTION(editor), 52, 10);
      break;
    case EDITOR_ROAM_AREA:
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
      break;
    default:
      editor->motionPreview = 0;
      editor->areaMoving = 0;
      break;
    }
  }
  editor->pad2B828 = 0;
  ShowSlidingEditorControl_022032e4(editor, &editor->areaPanel, refresh, 1);
  editor->areaControl.halfWidth = 128;
  editor->areaControl.halfHeight = 96;
  if (editor->state.current == EDITOR_ROAM_AREA) {
    editor->runtime.objects[editor->object].motion = 3;
    editor->runtime.objects[editor->object].movementArgs[0] = ClampUnsigned_021e389c(
        ReadRuleBits(ACTION(editor), 8, 4), 0, 3);
    editor->runtime.objects[editor->object].movementArgs[1] = 0;
    editor->runtime.objects[editor->object].speed = 2;
  }
  if (editor->state.current == EDITOR_START_AREA || editor->state.current == EDITOR_JUMP_AREA ||
      editor->state.current == EDITOR_ROAM_AREA) {
    StartEditorObjectMotionPreview(editor);
    ShowSetupStagePreview(editor);
  } else
    ShowSetupStagePreview(editor);
  switch (editor->state.current) {
  case EDITOR_START_AREA:
    DrawPromptTextLayer(editor, editor->images[1], GetMessageString(gMessageBank, 0x140096));
    break;
  case EDITOR_CONTACT_AREA:
    DrawPromptTextLayer(editor, editor->images[1], GetMessageString(gMessageBank, 0x14007D));
    break;
  case EDITOR_JUMP_AREA:
    DrawPromptTextLayer(editor, editor->images[1], GetMessageString(gMessageBank, 0x140065));
    break;
  case EDITOR_ROAM_AREA:
    DrawPromptTextLayer(editor, editor->images[1], GetMessageString(gMessageBank, 0x140072));
    break;
  }
  ResetEditorPanelControlVisibility(editor);
  UpdateRegionPopupButtons(editor);
  QueueTileLayerUpload(editor->tileGraphics[0]);
  LoadEditorRegionTilemap_021f81ac(editor, 1);
  DrawEditorRegionPreviewBox(editor);
  int locked = target_02206510(editor, editor->object,
                               editor->rule, editor->item);
  editor->areaControl.flags = (editor->areaControl.flags & ~CONTROL_BUSY) | ((locked & 1) << 7);
}
