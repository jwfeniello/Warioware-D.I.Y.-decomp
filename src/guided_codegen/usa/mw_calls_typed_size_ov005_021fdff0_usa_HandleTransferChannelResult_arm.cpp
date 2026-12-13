/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleTransferChannelResult ov005_021fdff0_usa_HandleTransferChannelResult
#define gNoCallback target_020bfc00
#define PlaySoundEffectAlt target_02005bb0
#define gMpMgr target_021a2b34
#define HandleTransferPromptChoiceState target_021fe940
#define IsTransferChannelIdle target_021ff5a0
#define HasTransferChannelResult target_0201dc60
#define ConfigureTransferPrompt target_021fff34
#define SetTransferChannelByte target_0220137c
#define RegisterTransferChannelItem target_021e9e20
#define RequestTransferChannelItem target_021ff748
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern u8 *gMpMgr;
extern MemberCallbackRecord target_02204fa0[], gNoCallback;
int HandleTransferPromptChoiceState(u8 *, int, int, int), IsTransferChannelIdle(u8 *),
    HasTransferChannelResult(u8 *);
void ConfigureTransferPrompt(u8 *, int, int, MemberCallbackRecord),
    PlaySoundEffectAlt(u8 *, int), SetTransferChannelByte(u8 *), RegisterTransferChannelItem(u8 *),
    RequestTransferChannelItem(u8 *, int);
}

extern "C" void HandleTransferChannelResult(u8 *s) {
  if (HandleTransferPromptChoiceState(s, 0, 1, 1)) {
    if (*(int *)(s + 0x2534) < 60)
      return;
    SetTransferChannelByte(s);
    if (s[0x28e60]) {
      PlaySoundEffectAlt(s + 0x4bb80, 15);
      MemberCallbackRecord action = target_02204fa0[442];
      action.encodedThisAdjustment -= 112;
      *(MemberCallbackRecord *)(s + 0x158) = action;
      *(MemberCallbackRecord *)(s + 0x2588) = gNoCallback;
    } else {
      ConfigureTransferPrompt(s, 1, 1, target_02204fa0[446]);
      *(MemberCallbackRecord *)(s + 0x2588) = target_02204fa0[449];
      RegisterTransferChannelItem(*(u8 **)(s + 0x28e7c));
      RequestTransferChannelItem(s, 3);
    }
  } else if (IsTransferChannelIdle(s) || HasTransferChannelResult(gMpMgr)) {
    PlaySoundEffectAlt(s + 0x4bb80, 15);
    MemberCallbackRecord action = target_02204fa0[452];
    action.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 0x158) = action;
    *(MemberCallbackRecord *)(s + 0x2588) = gNoCallback;
  }
}
