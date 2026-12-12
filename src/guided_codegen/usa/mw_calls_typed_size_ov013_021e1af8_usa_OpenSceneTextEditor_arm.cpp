/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenSceneTextEditor_021e1af8 ov013_021e1af8_usa_OpenSceneTextEditor
#define SetControlVisibility target_0200ea20
#define CloseControlIfOpen target_0200e4a4
#define SetAnimationActive target_0200ee2c
#define SceneThunk_CallMember38Virtual08_021e3440 target_021e3440
#define StartTransferTransitionPrompt target_021e4224
#define PickRandomMessageFromBank30 target_0203a588
#define ResetTextEditorState target_0203b330
#define InitializeNameKeyboardLayout target_0203ac8c
#define OpenTextEditorField target_0203cd4c
#define OpenTextInputEditor target_0203b350
#define LoadTwoResources target_0200136c
#define LoadScreenTilemap target_02009380
#define DrawEditorPromptBackground target_02038ca0
#define GetMessageString target_0200c3cc
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_021cad24[], target_021a0ad0[], StartTransferTransitionPrompt[],
    target_021e42d8[];
extern MemberCallbackRecord SceneThunk_CallMember38Virtual08_021e3440[];
void PickRandomMessageFromBank30(), ResetTextEditorState(u8 *),
    InitializeNameKeyboardLayout(u8 *, int, int, int, int), OpenTextEditorField(u8 *, int),
    OpenTextInputEditor(u8 *, u8 *), SetControlVisibility(u8 *, int),
    CloseControlIfOpen(u8 *), SetAnimationActive(u8 *, int), LoadTwoResources(u8 *),
    LoadScreenTilemap(u8 *, u8 *, int, int), DrawEditorPromptBackground(u8 *, u8 *, int);
}

extern "C" void OpenSceneTextEditor_021e1af8(u8 *s) {
  s[0x58] &= ~128;
  ResetTextEditorState(s + 53208);
  InitializeNameKeyboardLayout(s + 53208, 880, 12, 104, 52);
  OpenTextEditorField(s + 53208, 1);
  *(void (**)())(s + 99872) = PickRandomMessageFromBank30;
  u8 *data = *(u8 **)(target_021cad24 + 0xb2c);
  data[0x34] = 0;
  OpenTextInputEditor(s + 53208, data + 0x1c);
  SetControlVisibility(s + 53208, 1);
  MemberCallbackRecord cb0 = SceneThunk_CallMember38Virtual08_021e3440[2];
  cb0.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 99848) = cb0;
  MemberCallbackRecord cb1 = SceneThunk_CallMember38Virtual08_021e3440[18];
  cb1.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 99856) = cb1;
  CloseControlIfOpen(s + 97288);
  CloseControlIfOpen(s + 97656);
  CloseControlIfOpen(s + 98024);
  SetAnimationActive(s + 97288, 1);
  SetAnimationActive(s + 97656, 1);
  SetAnimationActive(s + 98024, 1);
  LoadTwoResources(StartTransferTransitionPrompt);
  LoadScreenTilemap(target_021a0ad0, target_021e42d8, 0, 0);
  SetControlVisibility(s + 9608, 0);
  SetControlVisibility(s + 10584, 0);
  SetControlVisibility(s + 12272, 0);
  SetControlVisibility(s + 22424, 0);
  SetControlVisibility(s + 23376, 0);
  SetControlVisibility(s + 23960, 0);
  SetControlVisibility(s + 24912, 0);
  DrawEditorPromptBackground(s, s + 9432, GetMessageString(target_021a2760, 786439));
}
