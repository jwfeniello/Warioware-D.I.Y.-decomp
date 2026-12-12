/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetEditorControls ov019_022061a0_usa_ResetEditorControls
#define SetControlVisibility target_0200ea20
#define DrawSceneMessage_021f19e4 target_021f19e4
#define LoadEditorPromptTilemap_021f7b18 target_021f7b18
/* NAMES END */
#include "src/guided_codegen/usa/ov019_editor_panel.h"
extern "C" {
void DrawSceneMessage_021f19e4(u8 *, int);
void LoadEditorPromptTilemap_021f7b18(u8 *, int);
}
extern "C" void ResetEditorControls(u8 *editor) {
  *(int *)(editor + 0x2b75c) = -1;
  *(int *)(editor + 0x10ff4) = 0;
  {
    MemberCallbackRecord p = {target_0220b5e0[59].functionAddress,
                              target_0220b5e0[59].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(editor + 0x11044) = p;
  }
  SetControlVisibility(editor + 0x110c0, 0);
  SetControlVisibility(editor + 0x11230, 0);
  SetControlVisibility(editor + 0x113a0, 0);
  SetControlVisibility(editor + 0x11510, 0);
  SetControlVisibility(editor + 0x11680, 0);
  DrawSceneMessage_021f19e4(editor, 0);
  LoadEditorPromptTilemap_021f7b18(editor, 0);
}
