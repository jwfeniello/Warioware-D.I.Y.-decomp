/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CommitEditorTextField ov012_021e3c60_usa_CommitEditorTextField
#define gSaveManagerHigh target_021cad24
#define WriteEditedText_0203b55c target_0203b55c
#define SetAnimationActive target_0200ee2c
#define IsMicrogameObjectNameTaken target_0203187c
#define GetObjectName target_02030f94
#define ClearTextFieldTerminator target_020315e4
#define DrawEditorTextFieldSprites target_021e74ec
#define ApplyTextFieldBuffer target_02037518
#define DrawCreatorNameText target_021e7594
#define RestartControlAnimation target_0200f274
#define PlaySoundEffect target_02005ba4
#define ResetTextEditorState target_0203b330
#define gNoCallback target_020bfc00
#define SizePromptToText target_020388fc
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ConfigurePromptWindow_02038514 target_02038514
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

extern "C" void CommitEditorTextField(u8 *s) {
  u8 name[25];
  WriteEditedText_0203b55c(s + 0x1e854, name, 0);
  if (*(short *)(s + 0x296a) != 0 ||
      !IsMicrogameObjectNameTaken((*(u8 **)(gSaveManagerHigh + 0xb2c)), name,
                       target_021a2ca8 - 1)) {
    switch (*(short *)(s + 0x296a)) {
    case 0:
      WriteEditedText_0203b55c(s + 0x1e854,
                      GetObjectName((*(u8 **)(gSaveManagerHigh + 0xb2c)),
                                      target_021a2ca8 - 1),
                      0);
      break;
    case 2:
      WriteEditedText_0203b55c(s + 0x1e854,
                      ClearTextFieldTerminator((*(u8 **)(gSaveManagerHigh + 0xb2c))), 0);
      DrawEditorTextFieldSprites(s);
      break;
    case 3: {
      u8 *data = (*(u8 **)(gSaveManagerHigh + 0xb2c));
      data[0x34] = 0;
      WriteEditedText_0203b55c(s + 0x1e854, data + 0x1c, 0);
      ApplyTextFieldBuffer(s + 0x920c);
      DrawCreatorNameText(s);
      break;
    }
    }
    RestartControlAnimation(s + 0x1e854, 8);
    MemberCallbackRecord cb = target_021ecd00[57];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 0x1e908) = cb;
    SetAnimationActive(s + 0x295f4, 0);
    SetAnimationActive(s + 0x29764, 0);
    s[0xcb0] &= ~1;
    SetAnimationActive(s + 0xcca4, 0);
    PlaySoundEffect(s + 0x285c, 8);
  } else {
    SizePromptToText(s, s + 0x27f8, GetMessageString(gMessageBank, 0xa0014),
                    608, 1, 11, 12, 20);
    ConfigurePromptWindow_02038514(s, gNoCallback, gNoCallback);
    ResetTextEditorState(s + 0x1e854);
  }
}
