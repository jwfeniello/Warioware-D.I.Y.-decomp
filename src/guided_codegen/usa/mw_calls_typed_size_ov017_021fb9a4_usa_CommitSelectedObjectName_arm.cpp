/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CommitSelectedObjectName ov017_021fb9a4_usa_CommitSelectedObjectName
#define WriteEditedText_0203b55c target_0203b55c
#define SetAnimationCallback target_0200ee5c
#define RestartControlAnimation target_0200f274
#define ResetTextEditorState target_0203b330
#define IsObjectAnimationNameTaken target_020318e8
#define GetObjectNameString target_02031018
#define SetAnimationActive target_0200ee2c
#define PlaySoundEffect target_02005ba4
#define UpdateEditorControlPair target_021fdc98
#define SetGraphicsToolEnabled target_021fefa4
#define IsMicrogameObjectNameTaken target_0203187c
#define ClearObjectNameEntry target_02030f94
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

extern "C" {
extern int target_021a2ba4;
void SetAnimationActive(u8 *, int),
    SetAnimationCallback(u8 *, int, MemberCallbackRecord),
    PlaySoundEffect(u8 *, int), UpdateEditorControlPair(u8 *),
    SetGraphicsToolEnabled(u8 *, int);
int IsMicrogameObjectNameTaken(u8 *, u8 *, int);
u8 *ClearObjectNameEntry(u8 *, int);
}

extern "C" void CommitSelectedObjectName(u8 *s) {
  u8 name[19];
  WriteEditedText_0203b55c(s + 0xfbd8, name, 0);
  u8 **game = &target_021cb850;
  if (!IsObjectAnimationNameTaken((*game), name, target_021a2ba4, *(int *)(s + 0xfbd0))) {
    WriteEditedText_0203b55c(
        s + 0xfbd8,
        GetObjectNameString((*game), target_021a2ba4, *(int *)(s + 0xfbd0)), 0);
    RestartControlAnimation(s + 0xfbd8, 8);
    MemberCallbackRecord cb = target_02205524[43];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 0xfc8c) = cb;
    SetAnimationActive(s + 0x1a978, 0);
    SetAnimationCallback(s + 0x9ec8, 0, target_020bfc00);
    SetAnimationCallback(s + 0xc84, 0, target_020bfc00);
    PlaySoundEffect(s + 0x2668, 8);
  } else {
    SizePromptToText(s, s + 0x2618, GetMessageString(gMessageBank, 0x100008),
                    512, 1, 11, 12, 20);
    ConfigurePromptWindow_02038514(s, target_020bfc00, target_020bfc00);
    ResetTextEditorState(s + 0xfbd8);
  }
}
