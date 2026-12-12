/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DispatchTransferResponse ov005_021e69ec_usa_DispatchTransferResponse
#define ReleaseTransferChannelItem target_021e6cbc
#define StartTransferPromptAction target_021fc26c
#define RequestTransferChannelItem target_021ff748
#define ShowTransferMenuPrompt target_021fcb2c
#define ResetChannelRequest target_020186dc
#define ConfigureTransferPrompt target_021fff34
#define GetTransferChannelChecked target_0201d91c
#define OpenMenuTransferPrompt target_021e7ab0
#define QueueTransferChannelItem target_021ff694
#define SetMessageArg target_0200c250
#define ExpandTextMarkers target_0200c084
#define QueueTransferChannelRequest target_021ff5e0
#define ReadTransferSelectionAndReply target_021e5a34
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define DrawTransferModeTilemap target_021fb9c4
#define SetTransferPromptEnabled target_02201bec
#define SetTransferSlotEnabled target_0220185c
#define SetTransferWidgetAnimations target_022025a8
#define ShowTransferModePanelLayout target_021fa784
#define SetControlVisibility target_0200ea20
#define ResetTransferChoiceWidgets5To6 target_021e8744
#define ShowTransferChoiceMessage target_021e8788
#define ConfigurePromptWindow_02038514 target_02038514
#define gNoCallback target_020bfc00
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
typedef MemberCallbackRecord CB;
extern "C" {
extern CB target_02204fa0[];
void DrawTransferModeTilemap(u8 *), SetTransferPromptEnabled(u8 *, int, int),
    SetTransferSlotEnabled(u8 *, int, int, int), SetTransferWidgetAnimations(u8 *, int),
    ReleaseTransferChannelItem(u8 *), ShowTransferModePanelLayout(u8 *, int),
    SetControlVisibility(void *, int), ConfigureTransferPrompt(u8 *, int, int, CB),
    ResetTransferChoiceWidgets5To6(u8 *), ShowTransferChoiceMessage(u8 *, void *);
}
extern "C" {
extern int target_021a2b34;
extern CB target_02205f88, target_02205f80, target_02205f78;
void GetTransferChannelChecked(int), ReleaseTransferChannelItem(u8 *), RequestTransferChannelItem(u8 *, int),
    OpenMenuTransferPrompt(u8 *), QueueTransferChannelItem(u8 *, int, u8 *, int),
    SetMessageArg(u8 *, int, int), ExpandTextMarkers(u8 *, int),
    ShowTransferMenuPrompt(u8 *, int, u8 *, u8 *), StartTransferPromptAction(u8 *, CB),
    QueueTransferChannelRequest(u8 *, int, u8 *, int), ResetChannelRequest(u8 *);
u8 ReadTransferSelectionAndReply(u8 *, int);
}

extern "C" void DispatchTransferResponse(u8 *s) {
  GetTransferChannelChecked(target_021a2b34);
  switch (ReadTransferSelectionAndReply(*(u8 **)(s + 0x28e7c), 1)) {
  case 0:
    break;
  case 1:
    if (s[0x25a1] && s[0x25ad])
      break;
    s[0x25ad] = 0;
    ReleaseTransferChannelItem(*(u8 **)(s + 0x28e7c));
    RequestTransferChannelItem(s, 3);
    OpenMenuTransferPrompt(s);
    return;
  case 2: {
    if (s[0x25a1] && s[0x25ad])
      break;
    s[0x25ad] = 0;
    ReleaseTransferChannelItem(*(u8 **)(s + 0x28e7c));
    RequestTransferChannelItem(s, 3);
    QueueTransferChannelItem(s, 0, s + 0x25c0, 4);
    if (s[0x25af]) {
      s[0x25af] = 0;
      SetMessageArg(s + 0x28cc8, 0, *(int *)(s + 0x39fb0));
      ExpandTextMarkers(s + 0x28cc8, GetMessageString(gMessageBank, 0x70039));
      ShowTransferMenuPrompt(s, *(int *)(s + 0x28ccc), s + 0x28610, s + 0x28b4c);
    } else
      ShowTransferMenuPrompt(s, GetMessageString(gMessageBank, 0x7003b), s + 0x28610,
                      s + 0x28b4c);
    CB cb = target_02204fa0[511];
    cb.encodedThisAdjustment -= 112;
    ConfigurePromptWindow_02038514(s, cb, gNoCallback);
    s[0x264c] |= 128;
    ConfigureTransferPrompt(s, 1, 1, target_02204fa0[510]);
    StartTransferPromptAction(s, target_02205f88);
    return;
  }
  case 3:
    s[0x25ad] = 0;
    if (s[0x25aa])
      StartTransferPromptAction(s, target_02205f80);
    else {
      *(int *)(s + 0x25c0) = *(int *)(s + 0x22b84);
      QueueTransferChannelRequest(s, 0, s + 0x25c0, 4);
      StartTransferPromptAction(s, target_02205f78);
    }
    break;
  }
  u8 *state = *(u8 **)(s + 0x28e7c);
  switch (*(int *)(state + 0x9c)) {
  case 0:
    break;
  case 1:
    break;
  case 2:
    break;
  case 3:
    ResetChannelRequest(state + 0x98);
    break;
  case 4:
    s[0x28e8c] = 1;
    ResetChannelRequest(state + 0x98);
    break;
  }
}
