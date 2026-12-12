/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateTransferResponse ov005_021e606c_usa_UpdateTransferResponse
#define PlaySoundEffectAlt target_02005bb0
#define IsTransferIdleFlagClear target_0220286c
#define IsAnimationFinished target_02047940
#define IsTransferWidgetActive target_02202b54
#define ReadTransferSelectionAndReply target_021e5a34
#define DispatchTransferResponse target_021e69ec
#define HideTransferPromptControls target_020387d4
#define HideTransferIconsAndSetPos_148 target_020360ac
#define DrawTransferModeTilemap target_021fb9c4
#define SetTransferPromptEnabled target_02201bec
#define SetTransferSlotEnabled target_0220185c
#define SetTransferWidgetAnimations target_022025a8
#define ReleaseTransferChannelItem target_021e6cbc
#define ShowTransferModePanelLayout target_021fa784
#define SetControlVisibility target_0200ea20
#define ConfigureTransferPrompt target_021fff34
#define ResetTransferChoiceWidgets5To6 target_021e8744
#define ShowTransferChoiceMessage target_021e8788
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
typedef MemberCallbackRecord CB;
struct Widget {
  u8 data[0x170];
};
extern "C" {
extern CB target_02204fa0[];
void DrawTransferModeTilemap(u8 *), SetTransferPromptEnabled(u8 *, int, int),
    SetTransferSlotEnabled(u8 *, int, int, int), SetTransferWidgetAnimations(u8 *, int),
    ReleaseTransferChannelItem(u8 *), ShowTransferModePanelLayout(u8 *, int),
    SetControlVisibility(void *, int), ConfigureTransferPrompt(u8 *, int, int, CB),
    ResetTransferChoiceWidgets5To6(u8 *), ShowTransferChoiceMessage(u8 *, void *);
}
struct Status {
  unsigned char low : 3;
  unsigned char shown : 1;
};
extern "C" {
int IsTransferIdleFlagClear(u8 *), IsAnimationFinished(void *), IsTransferWidgetActive(u8 *);
u8 ReadTransferSelectionAndReply(u8 *, int);
void DispatchTransferResponse(u8 *), HideTransferPromptControls(u8 *), HideTransferIconsAndSetPos_148(u8 *),
    PlaySoundEffectAlt(u8 *, int);
}

extern "C" void UpdateTransferResponse(u8 *s) {
  if (!IsTransferIdleFlagClear(s))
    return;
  int index = s[0x25aa] ? 3 : 4;
  u8 *w = s + 0x4adc + index * 0x170;
  if (*(int *)(w + 0x24) > 0 && !IsAnimationFinished(w + 0x24))
    return;
  if (((Status *)(s + 0x1bc))->shown) {
    u8 result = ReadTransferSelectionAndReply(*(u8 **)(s + 0x28e7c), 0);
    if (!IsTransferWidgetActive(s) || s[0x25ae])
      return;
    if (s[0x25ad]) {
      if ((unsigned)(result - 1) <= 1) {
        if (s[0x25a1] && s[0x25ad])
          goto end;
        if (*(int *)(s + 0x2534) < 60)
          return;
        HideTransferPromptControls(s);
        s[0x25ae] = 1;
        *(int *)(s + 0x25b0) = result;
        PlaySoundEffectAlt(s + 0x4bb80, 15);
        return;
      }
    } else {
      if ((unsigned)(result - 1) > 1 || *(int *)(s + 0x2534) < 60)
        return;
      HideTransferIconsAndSetPos_148(s);
      PlaySoundEffectAlt(s + 0x4bb80, 15);
      s[0x264c] |= 128;
      return;
    }
  }
end:
  DispatchTransferResponse(s);
}
