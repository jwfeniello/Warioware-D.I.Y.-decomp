/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenSceneTextEditor_021e0ec0 ov015_021e0ec0_usa_OpenSceneTextEditor
#define SetControlVisibility target_0200ea20
#define CloseControlIfOpen target_0200e4a4
#define SetAnimationActive target_0200ee2c
#define gSaveManagerHigh target_021cad24
#define gBgLayers target_021a0ad0
#define PickRandomMessageFromBank29 target_0203a4c8
#define ResetTextEditorState target_0203b330
#define InitializeNameKeyboardLayout target_0203ac8c
#define OpenTextEditorField target_0203cd4c
#define OpenTextInputEditor target_0203b350
#define LoadTwoResources target_0200136c
#define LoadScreenTilemap target_02009380
#define DrawEditorPromptBackground target_02038ca0
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 gSaveManagerHigh[], gBgLayers[], target_021e3ac4[],
    target_021e3b90[];
extern MemberCallbackRecord target_021e3040[];
void PickRandomMessageFromBank29(), ResetTextEditorState(u8 *),
    InitializeNameKeyboardLayout(u8 *, int, int, int, int), OpenTextEditorField(u8 *, int),
    OpenTextInputEditor(u8 *, u8 *), SetControlVisibility(u8 *, int),
    CloseControlIfOpen(u8 *), SetAnimationActive(u8 *, int), LoadTwoResources(u8 *),
    LoadScreenTilemap(u8 *, u8 *, int, int), DrawEditorPromptBackground(u8 *, u8 *, int);
}

extern "C" void OpenSceneTextEditor_021e0ec0(u8 *s) {
  s[0x58] &= ~128;
  ResetTextEditorState(s + 91220);
  InitializeNameKeyboardLayout(s + 91220, 880, 12, 104, 52);
  OpenTextEditorField(s + 91220, 1);
  *(void (**)())(s + 137884) = PickRandomMessageFromBank29;
  u8 *data = *(u8 **)(gSaveManagerHigh + 0xb2c);
  data[0x34] = 0;
  OpenTextInputEditor(s + 91220, data + 0x1c);
  SetControlVisibility(s + 91220, 1);
  MemberCallbackRecord cb0 = target_021e3040[23];
  cb0.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 137860) = cb0;
  MemberCallbackRecord cb1 = target_021e3040[3];
  cb1.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 137868) = cb1;
  CloseControlIfOpen(s + 135300);
  CloseControlIfOpen(s + 135668);
  CloseControlIfOpen(s + 136036);
  SetAnimationActive(s + 135300, 1);
  SetAnimationActive(s + 135668, 1);
  SetAnimationActive(s + 136036, 1);
  LoadTwoResources(target_021e3ac4);
  LoadScreenTilemap(gBgLayers, target_021e3b90, 0, 0);
  SetControlVisibility(s + 75188, 0);
  SetControlVisibility(s + 76164, 0);
  SetControlVisibility(s + 87916, 0);
  SetControlVisibility(s + 88868, 0);
  DrawEditorPromptBackground(s, s + 74968, GetMessageString(gMessageBank, 3407877));
}
