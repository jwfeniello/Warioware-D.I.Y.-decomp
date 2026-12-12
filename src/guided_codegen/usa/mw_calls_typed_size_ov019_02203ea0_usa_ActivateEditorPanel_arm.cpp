/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ActivateEditorPanel_02203ea0 ov019_02203ea0_usa_ActivateEditorPanel
#define SetControlVisibility target_0200ea20
#define InitCanvasSurface target_01ff82f0
#define FillBufferRange target_01ff8398
#define CopyTilesWithDefault target_01ff87cc
#define DrawSceneMessage_021f19e4 target_021f19e4
#define LoadEditorPromptTilemap_021f7b18 target_021f7b18
#define SetEditorListControlsVisibility target_02034430
#define PositionEditorPanel_02204164 target_02204164
/* NAMES END */
#include "src/guided_codegen/usa/ov019_editor_panel.h"
extern "C" {
void InitCanvasSurface(u8 *, int, int);
void FillBufferRange(u8 *, int);
void CopyTilesWithDefault(u8 *, int, int);
void DrawSceneMessage_021f19e4(u8 *, int);
void LoadEditorPromptTilemap_021f7b18(u8 *, int);
void target_021f9724(u8 *);
}
extern "C" void ActivateEditorPanel_02203ea0(u8 *editor) {
  SetEditorListControlsVisibility(editor + 0x5ed08, 0);
  SetControlVisibility(editor + 0xf370, 0);
  SetControlVisibility(editor + 0xf7e8, 0);
  SetControlVisibility(editor + 0xfe28, 0);
  SetControlVisibility(editor + 0x10fe8, 1);
  SetControlVisibility(editor + 0x117f0, 0);
  PositionEditorPanel_02204164(editor, target_020bfc00);
  {
    MemberCallbackRecord p = {target_0220b5e0[32].functionAddress,
                              target_0220b5e0[32].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(editor + 0xec5c) = p;
  }
  SetControlVisibility(editor + 0xec00, 1);
  InitCanvasSurface(editor + 0x25c8, 24, 16);
  FillBufferRange(editor + 0x25c8, 1);
  CopyTilesWithDefault(editor + 0x25c8, 39, 32);
  DrawSceneMessage_021f19e4(editor, 0);
  LoadEditorPromptTilemap_021f7b18(editor, 1);
  *(int *)(editor + 0x2b75c) = -1;
  target_021f9724(editor);
}
