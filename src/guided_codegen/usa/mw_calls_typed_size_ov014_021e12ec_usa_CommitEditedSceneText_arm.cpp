/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CommitEditedSceneText_021e12ec ov014_021e12ec_usa_CommitEditedSceneText
#define SetAnimationActive target_0200ee2c
#define WriteEditedText_0203b55c target_0203b55c
#define DrawSceneEditTextLabels_021e1dd8 target_021e1dd8
#define RestartControlAnimation target_0200f274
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
#define CloseControlIfOpen target_0200e4a4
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

extern "C" void CommitEditedSceneText_021e12ec(u8 *s) {
  target_021b5d24[0x34] = 0;
  WriteEditedText_0203b55c(s + 0x7318, target_021b5d40, 0);
  DrawSceneEditTextLabels_021e1dd8(s);
  RestartControlAnimation(s + 0x7318, 8);
  MemberCallbackRecord cb = target_021e2c00[21];
  cb.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 0x73cc) = cb;
  SetAnimationActive(s + 0x120b8, 0);
  SetAnimationActive(s + 0x12228, 0);
  s[0xcb0] &= ~1;
}
