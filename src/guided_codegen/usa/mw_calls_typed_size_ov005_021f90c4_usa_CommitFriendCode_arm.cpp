/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CommitFriendCode ov005_021f90c4_usa_CommitFriendCode
#define GetTransferContext_020263b8 target_020263b8
#define Transfer_Call02021ea0 target_02026614
#define Transfer_Call020221b8 target_020266b4
#define TransferCommitFriendCode target_02026674
#define strcmp target_020ab570
#define WriteEditedText_0203b55c target_0203b55c
#define MemCopyAsm target_020956d8
#define IncrementTransferCounter target_021f8634
#define ShowTransferMenuPrompt target_021fcb2c
#define UpdateTransferEntryScrollAnimation target_021f8c80
#define UpdateTransferChoiceWidgets target_02201a5c
#define SetTransferMenuAction target_021f8598
#define HideTransferPromptAndRestart target_021fbd50
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ConfigurePromptWindow_02038514 target_02038514
#define gNoCallback target_020bfc00
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
typedef unsigned long long U64;
extern "C" {
extern u8 *target_021a2b90;
extern int target_021a2bc8, target_021a2b84;
extern MemberCallbackRecord target_02204fa0[], target_02205048;
u8 *GetTransferContext_020263b8();
U64 Transfer_Call02021ea0(u8 *, int);
int Transfer_Call020221b8(u8 *, U64, int), TransferCommitFriendCode(u8 *, U64, int, int, int),
    strcmp(u8 *, u8 *);
void WriteEditedText_0203b55c(u8 *, signed char *, int),
    MemCopyAsm(u8 *, u8 *, int), IncrementTransferCounter(u8 *),
    ShowTransferMenuPrompt(u8 *, int, u8 *, u8 *), UpdateTransferEntryScrollAnimation(u8 *, int),
    UpdateTransferChoiceWidgets(u8 *, u8 *, int, int), SetTransferMenuAction(u8 *, int),
    HideTransferPromptAndRestart(u8 *, int, MemberCallbackRecord, int);
}

extern "C" void CommitFriendCode(u8 *s) {
  int unchanged = 0;
  int i;
  u8 *data;
  int error;
  int index;
  u8 *save = GetTransferContext_020263b8();
  signed char *digits = (signed char *)GetMessageString(gMessageBank, 31);
  *(U64 *)(target_021a2b90 + 0x744) = 0;
  signed char text[37];
  WriteEditedText_0203b55c(*(u8 **)(s + 0x22bd8), text, 1);
  data = target_021a2b90;
  U64 place = 100000000000ULL;
  for (i = 0; i < 12; ++i) {
    if (!text[3 * i])
      break;
    for (int j = 0; j < 10; ++j) {
      if (text[3 * i + 2] == digits[3 * j + 2]) {
        *(U64 *)(data + 0x744) += place * j;
        break;
      }
    }
    place /= 10;
  }
  index = target_021a2b84 + 5 * target_021a2bc8;
  int status;
  error = -1;
  if ((data + index)[0x69a]) {
    U64 code = *(U64 *)(data + 0x744);
    if (code == Transfer_Call02021ea0(save, index)) {
      status = 0;
      data = target_021a2b90;
      if (!strcmp(data + 0x730, data + 0x2e4 + index * 19))
        unchanged = 1;
    } else
      status = Transfer_Call020221b8(save, code, index);
  } else
    status = TransferCommitFriendCode(save, *(U64 *)(data + 0x744), 0, index, 0);
  switch (status) {
  case 0:
    if (!unchanged) {
      data = target_021a2b90;
      MemCopyAsm(data + 0x730, data + 0x2e4 + index * 19, 19);
      IncrementTransferCounter(s);
    }
    break;
  case 1:
  case 3:
    error = 0x70076;
    break;
  case 2:
    error = 0x70076;
    break;
  case 4:
    error = 0x70070;
    break;
  case 5:
    error = 0x70079;
    break;
  }
  if (error >= 0) {
    ShowTransferMenuPrompt(s, GetMessageString(gMessageBank, error), s + 0x28610,
                    s + 0x28b4c);
    MemberCallbackRecord cb = target_02204fa0[127];
    cb.encodedThisAdjustment -= 112;
    ConfigurePromptWindow_02038514(s, cb, gNoCallback);
  } else {
    UpdateTransferEntryScrollAnimation(s, 0);
    UpdateTransferChoiceWidgets(s, (u8 *)((unsigned)(s + 0x4adc) + 0x2e0), 1, 0);
    SetTransferMenuAction(s, 0);
    HideTransferPromptAndRestart(s, 0, target_02205048, 0);
  }
}
