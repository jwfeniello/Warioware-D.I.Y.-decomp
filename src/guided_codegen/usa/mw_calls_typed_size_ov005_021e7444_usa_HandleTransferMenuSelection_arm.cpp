/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleTransferMenuSelection ov005_021e7444_usa_HandleTransferMenuSelection
#define ShowTransferMenuPrompt target_021fcb2c
#define ShowMenuTransferMessage target_021e7218
#define OpenMenuTransferPrompt target_021e7ab0
#define SetMessageArg target_0200c250
#define ExpandTextMarkers target_0200c084
#define ReadTransferSelectionAndReply target_021e5a34
#define GetTransferMessageBuffer target_02202524
#define ConfigureTransferPrompt target_021fff34
#define StartTransferPromptAction target_021fc26c
#define ConfigurePromptWindow_020386ec target_020386ec
#define PlaySoundEffect target_02005ba4
#define RequestTransferChannelItem target_021ff748
#define QueueTransferChannelRequest target_021ff5e0
#define SelectTransferDialogSprites target_021fc8ec
#define CloseTransferDialog target_021ff514
#define PlaySoundEffectAlt target_02005bb0
#define ShowTransferErrorIndicator target_021fb020
#define IsTransferReceiveModeActive target_021ea9f4
#define GetTransferChannelStatus target_021ff998
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ConfigurePromptWindow_02038514 target_02038514
#define gNoCallback target_020bfc00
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
extern MemberCallbackRecord target_02205120;
void ShowMenuTransferMessage(u8 *), OpenMenuTransferPrompt(u8 *),
    SetMessageArg(u8 *, int, int), ExpandTextMarkers(u8 *, int),
    CloseTransferDialog(u8 *, int), PlaySoundEffectAlt(u8 *, int),
    ShowTransferErrorIndicator(u8 *);
int ReadTransferSelectionAndReply(u8 *, int), GetTransferMessageBuffer(u8 *, int),
    IsTransferReceiveModeActive(u8 *), GetTransferChannelStatus(u8 *);
}

extern "C" void HandleTransferMenuSelection(u8 *s) {
  if (s[0x25ad])
    ShowMenuTransferMessage(s);
  else {
    switch (ReadTransferSelectionAndReply(*(u8 **)(s + 0x28e7c), 1)) {
    case 3:
      OpenMenuTransferPrompt(s);
      break;
    case 4: {
      SetMessageArg(s + 0x28cc8, 11,
                      GetTransferMessageBuffer(s, *(int *)(s + 0x25b8)));
      ExpandTextMarkers(s + 0x28cc8, GetMessageString(gMessageBank, 0x7008a));
      ShowTransferMenuPrompt(s, *(int *)(s + 0x28ccc), s + 0x28610, s + 0x28b4c);
      MemberCallbackRecord cb = target_02204fa0[494];
      cb.encodedThisAdjustment -= 112;
      ConfigurePromptWindow_02038514(s, cb, gNoCallback);
      s[0x264c] &= ~128;
      break;
    }
    }
  }
}
