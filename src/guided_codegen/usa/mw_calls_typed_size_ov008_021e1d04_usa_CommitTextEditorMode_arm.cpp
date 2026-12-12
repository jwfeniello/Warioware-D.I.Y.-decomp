/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CommitTextEditorMode ov008_021e1d04_usa_CommitTextEditorMode
#define SetAnimationActive target_0200ee2c
#define WriteEditedText_0203b55c target_0203b55c
#define ShowControlWithParams target_02012198
#define MemCopyAsm target_020956d8
#define ValidateTextEditorLines target_0203cd60
#define ResetTextEditorState target_0203b330
#define RestartControlAnimation target_0200f274
#define gNoCallback target_020bfc00
#define SizePromptToText target_020388fc
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ConfigurePromptWindow_02038514 target_02038514
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern int target_021a2c34;
extern u8 *target_021cb850, target_021a2d4c[], target_021a2d5f[],
    target_021b5d24[], target_021b5d40[];
extern MemberCallbackRecord target_021e5540[];
int ValidateTextEditorLines(u8 *);
void WriteEditedText_0203b55c(u8 *, u8 *, int), ResetTextEditorState(u8 *),
    RestartControlAnimation(u8 *, int), SetAnimationActive(u8 *, int),
    ShowControlWithParams(u8 *, int, int, int, int), MemCopyAsm(u8 *, u8 *, int);
}

extern "C" void CommitTextEditorMode(u8 *s) {
  if (ValidateTextEditorLines(s + 0x2fb50)) {
    SizePromptToText(s, s + 0x2262c, GetMessageString(gMessageBank, 0x30008),
                    640, 1, 11, 12, 20);
    ConfigurePromptWindow_02038514(s, gNoCallback, gNoCallback);
    ResetTextEditorState(s + 0x2fb50);
  } else {
    switch (target_021a2c34) {
    case 0: {
      target_021b5d24[0x34] = 0;
      WriteEditedText_0203b55c(s + 0x2fb50, target_021b5d40, 0);
      RestartControlAnimation(s + 0x2fb50, 8);
      MemberCallbackRecord cb = target_021e5540[17];
      cb.encodedThisAdjustment -= 112;
      *(MemberCallbackRecord *)(s + 195588) = cb;
      SetAnimationActive(s + 0x3a8f0, 0);
      SetAnimationActive(s + 0x3aa60, 0);
      s[0xcb0] &= ~1;
      SetAnimationActive(s + 0x2395c, 1);
      SetAnimationActive(s + 0x23acc, 1);
      break;
    }
    case 1: {
      target_021b5d24[0x34] = 0;
      WriteEditedText_0203b55c(s + 0x2fb50, target_021b5d40, 0);
      ShowControlWithParams(s + 0x2fa44, 2, 16, 1, 1);
      MemberCallbackRecord cb = target_021e5540[27];
      cb.encodedThisAdjustment -= 112;
      *(MemberCallbackRecord *)(s + 195320) = cb;
      break;
    }
    case 2: {
      target_021b5d24[0x34] = 0;
      WriteEditedText_0203b55c(s + 0x2fb50, target_021b5d40, 0);
      ShowControlWithParams(s + 0x2fa44, 2, 16, 1, 1);
      MemberCallbackRecord cb = target_021e5540[5];
      cb.encodedThisAdjustment -= 112;
      *(MemberCallbackRecord *)(s + 195320) = cb;
      break;
    }
    }
    u8 **const game = &target_021cb850;
    u8 *data = *game;
    data[0x47] = 0;
    MemCopyAsm(target_021a2d4c, data + 0x35, 19);
    data = *game;
    data[0x5a] = 0;
    MemCopyAsm(target_021a2d5f, data + 0x48, 19);
  }
}
