/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfigureEditorCursor ov019_02203a44_usa_ConfigureEditorCursor
#define SetControlVisibility target_0200ea20
#define SetAllObjectsField target_02034460
#define StartEditorObjectMotionPreview target_021f908c
#define GetSpriteTileOffsetForEngine target_020168f8
#define LoadEditorCursorTilemap_021f7950 target_021f7950
#define SetEditorListControlsVisibility target_02034430
#define PositionEditorPanel_02204164 target_02204164
/* NAMES END */
#include "src/guided_codegen/usa/ov019_editor_panel.h"
extern "C" {
void SetAllObjectsField(u8 *, int), StartEditorObjectMotionPreview(u8 *), GetSpriteTileOffsetForEngine(u8 *),
    LoadEditorCursorTilemap_021f7950(u8 *, int);
}
static inline MemberCallbackRecord cursorCallback(int i) {
  MemberCallbackRecord p = target_0220b5e0[i];
  p.encodedThisAdjustment -= 112;
  return p;
}

extern "C" void ConfigureEditorCursor(u8 *s) {
  SetAllObjectsField(s + 0x5ed08, 0);
  SetEditorListControlsVisibility(s + 0x5ed08, 1);
  SetControlVisibility(s + 62320, 0);
  SetControlVisibility(s + 63464, 0);
  SetControlVisibility(s + 65064, 0);
  SetControlVisibility(s + 69608, 0);
  SetControlVisibility(s + 71664, 0);
  if ((*(int *)(s + 177968)) == 51 || (*(int *)(s + 177968)) == 52)
    SetEditorListControlsVisibility(s + 0x5ed08, 0);
  switch ((*(int *)(s + 177968))) {
  case 9:
  case 45:
  case 51:
  case 52:
    if (!s[0x2b82c])
      SetControlVisibility(s + 0x5ed20 + (*(int *)(s + 178024)) * 280, 0);
    else
      StartEditorObjectMotionPreview(s);
    break;
  }
  GetSpriteTileOffsetForEngine(s + 0x2b984);
  LoadEditorCursorTilemap_021f7950(s, 0);
  PositionEditorPanel_02204164(s, target_020bfc00);
  switch ((*(int *)(s + 177968))) {
  case 9:
  case 22:
  case 45:
  case 51:
  case 52:
    *(MemberCallbackRecord *)(s + 0xec5c) = cursorCallback(90);
    break;
  default:
    *(MemberCallbackRecord *)(s + 0xec5c) = cursorCallback(88);
    break;
  }
  SetControlVisibility(s + 0xec00, 1);
}
