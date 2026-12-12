/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenTransferPairPrompt ov005_021f6ccc_usa_OpenTransferPairPrompt
#define gNoCallback target_020bfc00
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define SetTransferPromptEnabled target_02201bec
#define SetTransferDialogText target_021fc71c
#define ConfigureTransferSelectionBindings target_021f9d50
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
typedef MemberCallbackRecord CB;
extern "C" {
extern CB target_02204fa0[], gNoCallback;
extern int target_021a2b80;
extern u8 gMessageBank[];
int GetMessageString(u8 *, int);
void SetTransferPromptEnabled(u8 *, int, int), SetTransferDialogText(u8 *, int, int),
    ConfigureTransferSelectionBindings(u8 *, int, int, int, int, CB, CB, CB, CB, CB);
}

extern "C" void OpenTransferPairPrompt(u8 *s, int a, int b,
                                                          u8 mode) {
  target_021a2b80 = 0;
  SetTransferPromptEnabled(s, 1, 1);
  CB t;
  t.words[0] = gNoCallback.words[0];
  t.words[1] = gNoCallback.words[1];
  ConfigureTransferSelectionBindings(s, 0, a, b, mode, target_02204fa0[47], t, t, t,
                  gNoCallback);
  SetTransferDialogText(s, GetMessageString(gMessageBank, 0x70021), 0);
}