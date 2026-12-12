/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenEditorTextField ov012_021e38e0_usa_OpenEditorTextField
#define SetControlVisibility target_0200ea20
#define gSaveManagerHigh target_021cad24
#define SetAnimationActive target_0200ee2c
#define InitializeNameKeyboardLayout target_0203ac8c
#define OpenTextEditorField target_0203cd4c
#define OpenTextInputEditor target_0203b350
#define DrawEditorPromptBackground target_02038ca0
#define CloseControlIfOpen target_0200e4a4
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define GetObjectName target_02030f94
#define ClearTextFieldTerminator target_020315e4
#define ResetTextEditorState target_0203b330
#define PickRandomMessageFromBank29 target_0203a4c8
#define LoadEditorTextFieldTilemap target_021e7ae0
#define IsMicrogameObjectNameTaken target_0203187c
#define WriteEditedText_0203b55c target_0203b55c
#define DrawEditorTextFieldSprites target_021e74ec
#define ApplyTextFieldBuffer target_02037518
#define DrawCreatorNameText target_021e7594
#define RestartControlAnimation target_0200f274
#define PlaySoundEffect target_02005ba4
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern int target_021a2ca8;
extern u8 gSaveManagerHigh[];
extern MemberCallbackRecord target_021ecd00[];
int IsMicrogameObjectNameTaken(u8 *, u8 *, int);
u8 *GetObjectName(u8 *, int), *ClearTextFieldTerminator(u8 *);
void WriteEditedText_0203b55c(u8 *, u8 *, int), DrawEditorTextFieldSprites(u8 *),
    ApplyTextFieldBuffer(u8 *), DrawCreatorNameText(u8 *), RestartControlAnimation(u8 *, int),
    SetAnimationActive(u8 *, int), PlaySoundEffect(u8 *, int),
    ResetTextEditorState(u8 *);
}
extern "C" {
void InitializeNameKeyboardLayout(u8 *, int, int, int, int), OpenTextEditorField(u8 *, int),
    OpenTextInputEditor(u8 *, u8 *), DrawEditorPromptBackground(u8 *, u8 *, int),
    SetControlVisibility(u8 *, int), PickRandomMessageFromBank29(), CloseControlIfOpen(u8 *),
    LoadEditorTextFieldTilemap(u8 *);
}

extern "C" void OpenEditorTextField(u8 *s) {
  s[0x58] &= ~128;
  ResetTextEditorState(s + 0x1e854);
  switch (*(short *)(s + 0x296a)) {
  case 0: {
    s[0x29e80] = 1;
    InitializeNameKeyboardLayout(s + 0x1e854, 880, 9, 104, 52);
    s[0x29e7a] = 0;
    OpenTextEditorField(s + 0x1e854, 0);
    OpenTextInputEditor(s + 0x1e854,
                    GetObjectName((*(u8 **)(gSaveManagerHigh + 0xb2c)),
                                    target_021a2ca8 - 1));
    DrawEditorPromptBackground(s, s + 0x2578, GetMessageString(gMessageBank, 655387));
    break;
  }
  case 2: {
    s[0x29e80] = 0;
    InitializeNameKeyboardLayout(s + 0x1e854, 880, 12, 104, 52);
    s[0x29e7a] = 1;
    OpenTextEditorField(s + 0x1e854, 0);
    OpenTextInputEditor(s + 0x1e854,
                    ClearTextFieldTerminator((*(u8 **)(gSaveManagerHigh + 0xb2c))));
    DrawEditorPromptBackground(s, s + 0x2578, GetMessageString(gMessageBank, 655388));
    break;
  }
  case 3: {
    s[0x29e80] = 0;
    InitializeNameKeyboardLayout(s + 0x1e854, 880, 12, 104, 52);
    s[0x29e7a] = 0;
    OpenTextEditorField(s + 0x1e854, 1);
    u8 *data = (*(u8 **)(gSaveManagerHigh + 0xb2c));
    data[0x34] = 0;
    OpenTextInputEditor(s + 0x1e854, data + 0x1c);
    DrawEditorPromptBackground(s, s + 0x2578, GetMessageString(gMessageBank, 655386));
    break;
  }
  }
  SetControlVisibility(s + 0x1e854, 1);
  MemberCallbackRecord cb0 = target_021ecd00[60];
  cb0.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 171652) = cb0;
  MemberCallbackRecord cb1 = target_021ecd00[59];
  cb1.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 171660) = cb1;
  MemberCallbackRecord cb2 = target_021ecd00[58];
  cb2.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 171668) = cb2;
  *(void (**)())(s + 0x29e9c) = PickRandomMessageFromBank29;
  CloseControlIfOpen(s + 169092);
  CloseControlIfOpen(s + 169460);
  CloseControlIfOpen(s + 169828);
  SetAnimationActive(s + 169092, 1);
  SetAnimationActive(s + 169460, 1);
  SetAnimationActive(s + 169828, 1);
  LoadEditorTextFieldTilemap(s);
  SetControlVisibility(s + 10388, 0);
  SetControlVisibility(s + 39292, 0);
  SetControlVisibility(s + 96412, 0);
  SetControlVisibility(s + 97732, 0);
  SetControlVisibility(s + 99052, 0);
  SetControlVisibility(s + 12108, 0);
  SetControlVisibility(s + 13796, 0);
  SetControlVisibility(s + 14748, 0);
  SetControlVisibility(s + 15700, 0);
  s[0x2f6c] |= 128;
}
