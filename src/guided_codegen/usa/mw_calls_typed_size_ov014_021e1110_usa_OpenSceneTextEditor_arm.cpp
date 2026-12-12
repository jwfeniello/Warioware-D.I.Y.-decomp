/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenSceneTextEditor_021e1110 ov014_021e1110_usa_OpenSceneTextEditor
#define CloseControlIfOpen target_0200e4a4
#define SetAnimationActive target_0200ee2c
#define gBgLayers target_021a0ad0
#define SetRecordSlotPickerVisibility target_021e180c
#define LoadTwoResources target_0200136c
#define LoadScreenTilemap target_02009380
#define ResetTextEditorState target_0203b330
#define InitializeNameKeyboardLayout target_0203ac8c
#define OpenTextEditorField target_0203cd4c
#define PickRandomMessageFromBank31 target_0203a648
#define OpenTextInputEditor target_0203b350
#define SetControlVisibility target_0200ea20
#define WriteEditedText_0203b55c target_0203b55c
#define DrawSceneEditTextLabels_021e1dd8 target_021e1dd8
#define RestartControlAnimation target_0200f274
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_021b5d24[], target_021b5d40[], target_021e395c[],
    target_021e3a14[], gBgLayers[];
extern MemberCallbackRecord target_021e2c00[];
void SetRecordSlotPickerVisibility(u8 *), LoadTwoResources(u8 *),
    LoadScreenTilemap(u8 *, u8 *, int, int), ResetTextEditorState(u8 *),
    InitializeNameKeyboardLayout(u8 *, int, int, int, int), OpenTextEditorField(u8 *, int),
    PickRandomMessageFromBank31(), OpenTextInputEditor(u8 *, u8 *), SetControlVisibility(u8 *, int),
    CloseControlIfOpen(u8 *), SetAnimationActive(u8 *, int),
    WriteEditedText_0203b55c(u8 *, u8 *, int), DrawSceneEditTextLabels_021e1dd8(u8 *),
    RestartControlAnimation(u8 *, int);
}

extern "C" void OpenSceneTextEditor_021e1110(u8 *s) {
  SetRecordSlotPickerVisibility(s);
  s[0x58] &= ~128;
  LoadTwoResources(target_021e395c);
  LoadScreenTilemap(gBgLayers, target_021e3a14, 0, 0);
  ResetTextEditorState(s + 0x7318);
  InitializeNameKeyboardLayout(s + 0x7318, 880, 12, 104, 52);
  OpenTextEditorField(s + 0x7318, 1);
  *(void (**)())(s + 0x12960) = PickRandomMessageFromBank31;
  target_021b5d24[0x34] = 0;
  OpenTextInputEditor(s + 0x7318, target_021b5d40);
  SetControlVisibility(s + 0x7318, 1);
  MemberCallbackRecord cb0 = target_021e2c00[54];
  cb0.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 76104) = cb0;
  MemberCallbackRecord cb1 = target_021e2c00[23];
  cb1.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 76112) = cb1;
  CloseControlIfOpen(s + 73544);
  CloseControlIfOpen(s + 73912);
  CloseControlIfOpen(s + 74280);
  SetAnimationActive(s + 73544, 1);
  SetAnimationActive(s + 73912, 1);
  SetAnimationActive(s + 74280, 1);
}
