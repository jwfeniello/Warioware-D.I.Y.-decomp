/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadEditorObjectPosition ov019_022008d0_usa_LoadEditorObjectPosition
#define ReadSignedRuleBits target_0202d6f8
#define ReadRuleBits target_0202d690
#define ClampUnsigned_021e389c target_021e389c
#define SetControlVisibility target_0200ea20
#define gSaveWriteRecord target_021cb850
#define GetObjectSize target_02030fec
#define SetEntryAnimation target_02011960
#define SetEditorObjectPositionClamped target_021fb9cc
#define JumpMotionToEnd target_0200d49c
#define IsObjectInFrontOf target_02031b7c
#define gMessageBank target_021a2760
#define gNoCallback target_020bfc00
#define GetMessageString target_0200c3cc
#define ShowSlidingEditorControl_022032e4 target_022032e4
#define DrawPromptTextLayer target_02038ca0
#define ResetEditorPanelControlVisibility target_021fc9c0
#define RestartMicrogameRuntime target_01ff9d5c
#define ShowSetupStagePreview target_02203a44
#define QueueTileLayerUpload target_020168f8
#define LoadEditorRegionTilemap_021f81ac target_021f81ac
#define SetDisplaySpriteFrame target_02032f98
#define SetDisplaySpriteStartArt target_02032fd8
/* NAMES END */
typedef unsigned char u8;
#include "generated/member_callback.h"
#include "wwdiy/microgame_editor.h"
extern "C" {
extern u8 *gSaveWriteRecord;  /* CurrentGame: the game being edited */
extern u8 gMessageBank[];
extern MemberCallbackRecord gNoCallback;  /* the empty callback */
int ReadRuleBits(const void *bits, int start, int width), ClampUnsigned_021e389c(int, int, int),
    ReadSignedRuleBits(const void *bits, int start, int width), GetMessageString(u8 *, int),
    /* Probably IsRuleItemLocked (renames file): 1 when the item may not be edited. */
    target_02206510(MicrogameEditor *, int object, int rule, int item);
void SetControlVisibility(void *, int),
    ShowSlidingEditorControl_022032e4(MicrogameEditor *, EditorPanel *, int reverse, int horizontal),
    DrawPromptTextLayer(MicrogameEditor *, u8 *image, int text),
    ResetEditorPanelControlVisibility(MicrogameEditor *);
void RestartMicrogameRuntime(MicrogameRuntime *), ShowSetupStagePreview(MicrogameEditor *),
    QueueTileLayerUpload(u8 *tileGraphic),
    LoadEditorRegionTilemap_021f81ac(MicrogameEditor *, int);
void SetDisplaySpriteFrame(EditorSprite *, u8 *game, int object, int art, int),
    SetDisplaySpriteStartArt(EditorSprite *, u8 *game, int object),
    SetEntryAnimation(EditorControl *, int, int),
    SetEditorObjectPositionClamped(MicrogameEditor *, int x, int y, int sound),
    JumpMotionToEnd(u8 *animation);
/* GetObjectSize: the object's size n, (n + 1) * 16 pixels. */
int IsObjectInFrontOf(u8 *game, int object, int other), GetObjectSize(u8 *game, int object);
}
/* EditorControl.inputFlags bit 0 (CONTROL_ENABLED) as a bit-field. */
struct EnabledBit {
  unsigned char enabled : 1;
};
/* EditorControl.flags bit 3 (CONTROL_VISIBLE) as a bit-field. */
struct VisibleBit {
  unsigned char a : 3, visible : 1;
};

#define TOOLBAR(i) controls2AC8[i]
/* SavedObject bytes 0x85 and 0x86 (stageOffsetX/86 in wwdiy/microgame.h),
 * read signed: where the art stands over the background in the graphics
 * editor, from (96, 64). It is the default start position. */
#define OBJECT_START_X(game, object) \
  (*(signed char *)(((game) + (object) * GAME_OBJECT_RECORD_SIZE) + (GAME_OBJECT_RECORDS + 0x85)))
#define OBJECT_START_Y(game, object) \
  (*(signed char *)(((game) + (object) * GAME_OBJECT_RECORD_SIZE) + (GAME_OBJECT_RECORDS + 0x86)))
#define AREA_CENTRE_X 96
#define AREA_CENTRE_Y 64
#define AREA_ORIGIN 32
/* Positions of the action being edited (bit start, width; signed). */
#define ACTION(editor) (&(editor)->editingRule.actions[(editor)->actionIndex])

/* Opens the position set-up (positionPanel) of states 8 and 11 (start
 * position), 34, 36, 38, 44, 47 and 54. Makes ruleDisplay the runtime's
 * display and restarts the runtime. The position (areaLeft, areaTop)
 * starts, for a new rule or changed action unless `refresh` is set, at
 * the object's current position (states 34, 44; 38 when action bits 8-9
 * are 0, else the stored point at bits 16/26), at (96, 64) + the
 * object's default offset (state 8) or at (96, 64); otherwise it is read
 * from the action (bits 17/27, 22/32, 16/26, 38/48 or 12/22 by state).
 * Clears pad2B828 and slides the panel in. positionSprite shows the object
 * with previewArt at the position + 32 (its callback74 cleared). In
 * states 11, 47, 36 and 54 the position is relative to another object
 * (action bits 13-16, 18-21, 12-15, 8-11): referenceSprite shows that object
 * (layer 2 when IsObjectInFrontOf(object, other), else 1) and
 * positionControls[1] its size; otherwise both are hidden. positionControls[2]
 * shows the object's size at the position. Moves the object there
 * (SetEditorObjectPositionClamped) and, relative to another object, puts
 * its ruleDisplay sprite at that object's sprite + position - (96, 64).
 * Draws the state's title prompt on images[1], enables toolbar [9] and
 * [11] and disables [10] and [12], and gives positionSprite and
 * positionControls[0] CONTROL_BUSY when the item is locked. */
extern "C" void LoadEditorObjectPosition(MicrogameEditor *editor, int refresh) {
  editor->runtime.display = (Display *)&editor->ruleDisplay;
  RestartMicrogameRuntime(&editor->runtime);
  if (!refresh && (editor->newRule || editor->actionChanged)) {
    switch (editor->state.current) {
    case EDITOR_GO_START_POINT:
    case EDITOR_JUMP_POINT:
      editor->areaLeft = editor->runtime.objects[editor->object].x / 4096;
      editor->areaTop = editor->runtime.objects[editor->object].y / 4096;
      break;
    case EDITOR_GO_TARGET_POINT:
      switch (ClampUnsigned_021e389c(ReadRuleBits(ACTION(editor), 8, 2), 0, 1)) {
      case 0:
        editor->areaLeft = editor->runtime.objects[editor->object].x / 4096;
        editor->areaTop = editor->runtime.objects[editor->object].y / 4096;
        break;
      case 1:
        editor->areaLeft = ReadSignedRuleBits(ACTION(editor), 16, 10);
        editor->areaTop = ReadSignedRuleBits(ACTION(editor), 26, 10);
        break;
      }
      break;
    case EDITOR_START_POINT:
      editor->areaLeft = AREA_CENTRE_X + OBJECT_START_X(gSaveWriteRecord, editor->object);
      editor->areaTop = AREA_CENTRE_Y + OBJECT_START_Y(gSaveWriteRecord, editor->object);
      break;
    default:
      editor->areaLeft = AREA_CENTRE_X;
      editor->areaTop = AREA_CENTRE_Y;
      break;
    }
  } else {
    switch (editor->state.current) {
    case EDITOR_START_POINT:
    case EDITOR_START_ATTACH_POINT:
      editor->areaLeft = ReadSignedRuleBits(ACTION(editor), 17, 10);
      editor->areaTop = ReadSignedRuleBits(ACTION(editor), 27, 10);
      break;
    case EDITOR_JUMP_POINT:
    case EDITOR_JUMP_OBJECT_POINT:
      editor->areaLeft = ReadSignedRuleBits(ACTION(editor), 22, 10);
      editor->areaTop = ReadSignedRuleBits(ACTION(editor), 32, 10);
      break;
    case EDITOR_GO_START_POINT:
    case EDITOR_GO_START_OBJECT_POINT:
      editor->areaLeft = ReadSignedRuleBits(ACTION(editor), 16, 10);
      editor->areaTop = ReadSignedRuleBits(ACTION(editor), 26, 10);
      break;
    case EDITOR_GO_TARGET_POINT:
      editor->areaLeft = ReadSignedRuleBits(ACTION(editor), 38, 10);
      editor->areaTop = ReadSignedRuleBits(ACTION(editor), 48, 10);
      break;
    case EDITOR_TARGET_OBJECT_POINT:
      editor->areaLeft = ReadSignedRuleBits(ACTION(editor), 12, 10);
      editor->areaTop = ReadSignedRuleBits(ACTION(editor), 22, 10);
      break;
    }
  }
  editor->pad2B828 = 0;
  ShowSlidingEditorControl_022032e4(editor, &editor->positionPanel, refresh, 1);
  EditorSprite *sprite = &editor->positionSprite;
  short x = editor->areaLeft + AREA_ORIGIN,
        y = editor->areaTop + AREA_ORIGIN;
  int other;
  u8 **const game = &gSaveWriteRecord;
  *(MemberCallbackRecord *)&editor->positionSprite.callback74 = gNoCallback;
  SetDisplaySpriteFrame(sprite, (*game), editor->object, editor->previewArt, 0);
  editor->positionSprite.x = x;
  editor->positionSprite.y = y;
  SetControlVisibility(&editor->referenceSprite, 0);
  other = -1;
  switch (editor->state.current) {
  case EDITOR_START_ATTACH_POINT:
    other = ClampUnsigned_021e389c(ReadRuleBits(ACTION(editor), 13, 4), 0, 14);
    break;
  case EDITOR_JUMP_OBJECT_POINT:
    other = ClampUnsigned_021e389c(ReadRuleBits(ACTION(editor), 18, 4), 0, 14);
    break;
  case EDITOR_GO_START_OBJECT_POINT:
    other = ClampUnsigned_021e389c(ReadRuleBits(ACTION(editor), 12, 4), 0, 14);
    break;
  case EDITOR_TARGET_OBJECT_POINT:
    other = ClampUnsigned_021e389c(ReadRuleBits(ACTION(editor), 8, 4), 0, 14);
    break;
  }
  SetControlVisibility(&editor->positionControls[1], 0);
  if (other != -1) {
    SetControlVisibility(&editor->referenceSprite, 1);
    SetDisplaySpriteStartArt(&editor->referenceSprite, (*game), other);
    editor->referenceSprite.layer = IsObjectInFrontOf((*game), editor->object, other) ? 2 : 1;
    SetControlVisibility(&editor->positionControls[1], 1);
    SetEntryAnimation(&editor->positionControls[1], 0, GetObjectSize((*game), other));
  }
  SetEntryAnimation(&editor->positionControls[2], 0, GetObjectSize((*game), editor->object));
  editor->positionControls[2].x = x;
  editor->positionControls[2].y = y;
  SetEditorObjectPositionClamped(editor, editor->areaLeft, editor->areaTop, 0);
  if (other != -1) {
    EditorSprite *sprites = editor->ruleDisplay.sprites;
    EditorSprite *reference = &sprites[editor->referenceSprite.object];
    int screenX = x + reference->x;
    int screenY = y + reference->y;
    EditorSprite *moved = &sprites[editor->object];
    moved->x = screenX - 128;
    moved->y = screenY - 96;
  }
  ShowSetupStagePreview(editor);
  int title;
  switch (editor->state.current) {
  case EDITOR_JUMP_POINT:
    title = 0x140064;
    break;
  case EDITOR_JUMP_OBJECT_POINT:
    title = 0x140062;
    break;
  case EDITOR_GO_START_POINT:
    title = 0x14006D;
    break;
  case EDITOR_GO_START_OBJECT_POINT:
    title = 0x14006C;
    break;
  case EDITOR_GO_TARGET_POINT:
    title = 0x140068;
    break;
  case EDITOR_TARGET_OBJECT_POINT:
    title = 0x14005E;
    break;
  default:
    title = 0x140095;
    break;
  }
  DrawPromptTextLayer(editor, editor->images[1], GetMessageString(gMessageBank, title));
  ResetEditorPanelControlVisibility(editor);
  ((EnabledBit *)&editor->TOOLBAR(9).inputFlags)->enabled = 1;
  ((EnabledBit *)&editor->TOOLBAR(11).inputFlags)->enabled = 1;
  ((EnabledBit *)&editor->TOOLBAR(10).inputFlags)->enabled = 0;
  ((EnabledBit *)&editor->TOOLBAR(12).inputFlags)->enabled = 0;
  JumpMotionToEnd(editor->TOOLBAR(10).animation);
  JumpMotionToEnd(editor->TOOLBAR(12).animation);
  QueueTileLayerUpload(editor->tileGraphics[0]);
  LoadEditorRegionTilemap_021f81ac(editor, !((VisibleBit *)&editor->referenceSprite.flags)->visible);
  {
    int locked = target_02206510(editor, editor->object, editor->rule, editor->item);
    editor->positionSprite.flags = (editor->positionSprite.flags & ~CONTROL_BUSY) | ((locked & 1) << 7);
  }
  {
    int locked = target_02206510(editor, editor->object, editor->rule, editor->item);
    editor->positionControls[0].flags = (editor->positionControls[0].flags & ~CONTROL_BUSY) | ((locked & 1) << 7);
  }
}
