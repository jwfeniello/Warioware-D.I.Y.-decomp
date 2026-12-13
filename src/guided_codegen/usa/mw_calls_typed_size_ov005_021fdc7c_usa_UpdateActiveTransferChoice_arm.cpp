/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateActiveTransferChoice ov005_021fdc7c_usa_UpdateActiveTransferChoice
#define gMpMgr target_021a2b34
#define gNoCallback target_020bfc00
#define HandleTransferPromptChoiceState target_021fe940
#define IsTransferChannelIdle target_021ff5a0
#define PlaySoundEffectAlt target_02005bb0
#define SetTransferChannelByte target_0220137c
#define SetTransferChoiceFlags target_0201de60
#define UpdateTransferChannelInfo target_021ff8f0
#define HasTransferChannelResult target_0201dc60
#define ConfigureTransferPrompt target_021fff34
#define RegisterTransferChannelItem target_021e9e20
#define RequestTransferChannelItem target_021ff748
#define ReadTransferSelectionAndReply target_021e5a34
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
struct Flags {
  unsigned char low : 3, active : 1, high : 4;
};
extern "C" {
void SetTransferChoiceFlags(u8 *), UpdateTransferChannelInfo(u8 *);
int ReadTransferSelectionAndReply(u8 *, int);
}

extern "C" void UpdateActiveTransferChoice(u8 *s) {
  int active = ((Flags *)(s + 0xb34))->active ? 1 : 0;
  if (HandleTransferPromptChoiceState(s, 0, 1, 1)) {
    if (active && *(int *)(s + 0x2534) >= 60) {
      SetTransferChannelByte(s);
      PlaySoundEffectAlt(s + 0x4bb80, 15);
      MemberCallbackRecord action = target_02204fa0[206];
      action.encodedThisAdjustment -= 112;
      *(MemberCallbackRecord *)(s + 0x158) = action;
      *(MemberCallbackRecord *)(s + 0x2588) = gNoCallback;
    }
  } else if (active && IsTransferChannelIdle(s)) {
    SetTransferChoiceFlags(gMpMgr);
    UpdateTransferChannelInfo(s);
    *(MemberCallbackRecord *)(s + 0x2588) = target_02204fa0[208];
  }
}
