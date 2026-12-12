/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenSelectedTransferEntry ov005_021ed5c0_usa_OpenSelectedTransferEntry
#define gNoCallback target_020bfc00
#define ShowTransferMenuPrompt target_021fcb2c
#define GetTransferRecordInPair target_021ed528
#define GetCurrentTransferEntryName target_021ee154
#define SetMessageArg target_0200c250
#define ExpandTextMarkers target_0200c084
#define ConfigureTransferTransition target_0220276c
#define SetTransferPromptCallback target_021fc004
#define ConfigureTransferPrompt target_021fff34
#define StartTransferPromptAction target_021fc26c
#define ConfigurePromptWindow_020386ec target_020386ec
#define PlaySoundEffect target_02005ba4
#define RequestTransferChannelItem target_021ff748
#define QueueTransferChannelRequest target_021ff5e0
#define SelectTransferDialogSprites target_021fc8ec
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ConfigurePromptActions_02038290 target_02038290
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_02204fa0[], target_02205fa0[],
    target_02205e38;
void ConfigureTransferPrompt(u8 *, int, int, MemberCallbackRecord),
    StartTransferPromptAction(u8 *, MemberCallbackRecord),
    ShowTransferMenuPrompt(u8 *, int, u8 *, u8 *),
    ConfigurePromptWindow_020386ec(u8 *, u8 *, MemberCallbackRecord),
    PlaySoundEffect(u8 *, int), RequestTransferChannelItem(u8 *, u8),
    QueueTransferChannelRequest(u8 *, int, u8 *, int);
u8 *SelectTransferDialogSprites(u8 *, int);
}
extern "C" {
extern int target_021a2b80, target_021a2bd0;
extern MemberCallbackRecord target_022057d0;
u8 *GetTransferRecordInPair(u8 *, int, int);
int GetCurrentTransferEntryName(u8 *);
void SetMessageArg(u8 *, int, int), ExpandTextMarkers(u8 *, int),
    ConfigureTransferTransition(u8 *, MemberCallbackRecord, int, int, int),
    SetTransferPromptCallback(u8 *, int, MemberCallbackRecord);
}

extern "C" void OpenSelectedTransferEntry(u8 *s) {
  if (*(int *)(GetTransferRecordInPair(s, target_021a2b80, target_021a2bd0) + 8)) {
    int number = GetCurrentTransferEntryName(s);
    if (number) {
      SetMessageArg(s + 0x28cc8, 11, number);
      ExpandTextMarkers(s + 0x28cc8, GetMessageString(gMessageBank, 0x70041));
      ShowTransferMenuPrompt(s, *(int *)(s + 0x28ccc), s + 0x28610, s + 0x28b4c);
      MemberCallbackRecord cb = target_02204fa0[317];
      cb.encodedThisAdjustment -= 112;
      ConfigurePromptActions_02038290(s, s + 0x28610, cb, gNoCallback, gNoCallback,
                      gNoCallback, gNoCallback);
    }
  } else {
    ConfigureTransferTransition(s, target_022057d0, 1, 0, 1);
    SetTransferPromptCallback(s, 0, gNoCallback);
  }
}
