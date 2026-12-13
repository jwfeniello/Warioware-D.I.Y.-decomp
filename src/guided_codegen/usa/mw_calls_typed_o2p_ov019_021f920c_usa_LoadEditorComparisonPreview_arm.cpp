/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadEditorComparisonPreview ov019_021f920c_usa_LoadEditorComparisonPreview
#define SetControlVisibility target_0200ea20
#define UpdateEditorObjectAnimationRecord target_02032fd8
#define IsObjectInFrontOf target_02031b7c
#define ClampUnsigned_021e389c target_021e389c
#define ReadRuleBits target_0202d690
#define gSaveWriteRecord target_021cb850
#define UpdateEditorAnimationE8 target_02011910
#define SetWidgetPosition target_0200e560
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef int s32;
#include "wwdiy/microgame_editor.h"
extern "C" {
extern u8 *gSaveWriteRecord;  /* CurrentGame: the game being edited */
extern MemberCallbackRecord target_0220b5e0[];  /* the editor's member callbacks */
void UpdateEditorAnimationE8(EditorControl *), UpdateEditorObjectAnimationRecord(EditorSprite *, u8 *game, int object),
    SetWidgetPosition(EditorSprite *, short, short), SetControlVisibility(EditorSprite *, int);
int IsObjectInFrontOf(u8 *game, int object, int other), ClampUnsigned_021e389c(int, int, int),
    ReadRuleBits(SavedAction *, int, int);
}
/* Editor callback `n` with its this adjustment reduced by 112, for a
 * control callback slot. */
static inline MemberCallbackRecord callback(int n) {
  MemberCallbackRecord c = target_0220b5e0[n];
  c.encodedThisAdjustment -= 112;
  return c;
}

#define PREVIEW_STEP_CALLBACK 76

/* Sets up the preview of the action being edited on panelF370: puts
 * spriteF5B8 at previewX/previewY (both cleared first, so at 0, 0) showing
 * the selected object with `option` as its playback and artSpeed as its
 * speed. Then by state: 39 places it at (96, 64); 40 at (46, 64) when bits
 * 36-37 of the action are 2, else at (96, 64); 55 places it at (40, 64)
 * and shows the object named by action bits 8-11 on spriteF6D0 at
 * (152, 64), on layer 3 or 2 by IsObjectInFrontOf. spriteF6D0 is hidden
 * otherwise. Clears panelF370's time and sets its onUpdate to callback 76. */
extern "C" void LoadEditorComparisonPreview(MicrogameEditor *editor) {
  s16 layer;
  s32 state;
  s32 previewY;
  s32 previewX;
  s32 otherObject;

  editor->previewX = 0;
  editor->previewY = 0;
  UpdateEditorAnimationE8(&editor->controlF448);
  u8 **const model = &gSaveWriteRecord;
  UpdateEditorObjectAnimationRecord(&editor->spriteF5B8, (*model), editor->object);
  editor->spriteF5B8.playback = editor->option;
  editor->spriteF5B8.speedOverride = editor->artSpeed;
  previewX = editor->previewX;
  previewY = editor->previewY;
  SetWidgetPosition(&editor->spriteF5B8, (s16)(previewX / 4096),
                  (s16)(previewY / 4096));
  state = editor->state.current;
  switch (state) {
  case 39:
    editor->spriteF5B8.x = 96;
    editor->spriteF5B8.y = 64;
    SetControlVisibility(&editor->spriteF6D0, 0U);
    break;
  case 40:
    if (ClampUnsigned_021e389c(ReadRuleBits(&editor->editingRule.actions[editor->actionIndex], 36, 2), 0, 2) == 2) {
      editor->spriteF5B8.x = 46;
      editor->spriteF5B8.y = 64;
      SetControlVisibility(&editor->spriteF6D0, 0U);
    } else {
      editor->spriteF5B8.x = 96;
      editor->spriteF5B8.y = 64;
      SetControlVisibility(&editor->spriteF6D0, 0U);
    }
    break;
  case 55:
    otherObject = ClampUnsigned_021e389c(ReadRuleBits(&editor->editingRule.actions[editor->actionIndex], 8, 4), 0, 14);
    editor->spriteF5B8.x = 40;
    editor->spriteF5B8.y = 64;
    UpdateEditorObjectAnimationRecord(&editor->spriteF6D0, (*model), otherObject);
    editor->spriteF6D0.x = 152;
    editor->spriteF6D0.y = 64;
    SetControlVisibility(&editor->spriteF6D0, 1U);
    if (IsObjectInFrontOf((*model), editor->object, otherObject) != 0) {
      layer = 3;
    } else {
      layer = 2;
    }
    editor->spriteF6D0.layer = layer;
    editor->spriteF6D0.started = 0;
    break;
  }
  editor->panelF370.time = 0;
  *(MemberCallbackRecord *)&editor->panelF370.onUpdate = callback(PREVIEW_STEP_CALLBACK);
}
