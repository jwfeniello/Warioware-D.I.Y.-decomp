/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SaveEditedObjectName ov017_021fc184_usa_SaveEditedObjectName
#define WriteEditedText_0203b55c target_0203b55c
#define RestartControlAnimation target_0200f274
#define ResetTextEditorState target_0203b330
#define IsObjectAnimationNameTaken target_020318e8
#define GetObjectNameString target_02031018
#define SizePromptToText target_020388fc
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ConfigurePromptWindow_02038514 target_02038514
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 *target_021cb850;
extern int target_021a2c64, target_021a2ba0;
extern MemberCallbackRecord target_02205524[];
void WriteEditedText_0203b55c(u8 *, u8 *, int), RestartControlAnimation(u8 *, int),
    ResetTextEditorState(u8 *);
int IsObjectAnimationNameTaken(u8 *, u8 *, int, int);
u8 *GetObjectNameString(u8 *, int, int);
}

extern "C" void SaveEditedObjectName(u8 *s) {
  u8 name[19];
  WriteEditedText_0203b55c(s + 0xfbd8, name, 0);
  u8 **game = &target_021cb850;
  if (!IsObjectAnimationNameTaken((*game), name, target_021a2c64, target_021a2ba0)) {
    WriteEditedText_0203b55c(s + 0xfbd8,
                    GetObjectNameString((*game), target_021a2c64, target_021a2ba0),
                    0);
    *(MemberCallbackRecord *)(s + 0xfc34) = target_020bfc00;
    RestartControlAnimation(s + 0xfbd8, 8);
    MemberCallbackRecord cb = target_02205524[35];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 0xfc8c) = cb;
  } else {
    SizePromptToText(s, s + 0x2618, GetMessageString(gMessageBank, 0x100008),
                    512, 1, 11, 12, 20);
    ConfigurePromptWindow_02038514(s, target_020bfc00, target_020bfc00);
    ResetTextEditorState(s + 0xfbd8);
  }
}
