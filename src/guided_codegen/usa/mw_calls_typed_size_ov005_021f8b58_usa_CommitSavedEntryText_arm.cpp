/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CommitSavedEntryText ov005_021f8b58_usa_CommitSavedEntryText
#define HideTransferPromptAndRestart target_021fbd50
#define UpdateTransferEntryScrollAnimation target_021f8c80
#define UpdateTransferChoiceWidgets target_02201a5c
#define SetTransferMenuAction target_021f8598
#define WriteEditedText_0203b55c target_0203b55c
#define GetTransferContext_020263b8 target_020263b8
#define MemCopyAsm target_020956d8
#define strcmp target_020ab570
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern int target_021a2bc8, target_021a2b84;
extern u8 *target_021a2b90;
extern u8 target_021a2b5f;
extern MemberCallbackRecord target_022053e0, target_022053d8;
void UpdateTransferEntryScrollAnimation(u8 *, int), UpdateTransferChoiceWidgets(u8 *, u8 *, int, int),
    SetTransferMenuAction(u8 *, int), WriteEditedText_0203b55c(u8 *, u8 *, int),
    GetTransferContext_020263b8(), MemCopyAsm(u8 *, u8 *, int),
    HideTransferPromptAndRestart(u8 *, int, MemberCallbackRecord, int);
int strcmp(u8 *, u8 *);
}

extern "C" void CommitSavedEntryText(u8 *s) {
  UpdateTransferEntryScrollAnimation(s, 0);
  UpdateTransferChoiceWidgets(s, (u8 *)((unsigned)(s + 0x4adc) + 0x2e0), 1, 0);
  SetTransferMenuAction(s, 0);
  WriteEditedText_0203b55c(*(u8 **)(s + 0x22bd8), target_021a2b90 + 0x730, 0);
  GetTransferContext_020263b8();
  int i = target_021a2b84 + 5 * target_021a2bc8;
  u8 *data = target_021a2b90;
  if ((data + i)[0x69a]) {
    if (strcmp(data + 0x730, data + 0x2e4 + 19 * i)) {
      MemCopyAsm(data + 0x730, data + 0x2e4 + 19 * i, 19);
      target_021a2b5f = 1;
    }
    HideTransferPromptAndRestart(s, 0, target_022053e0, 0);
  } else
    HideTransferPromptAndRestart(s, 0, target_022053d8, 1);
}
