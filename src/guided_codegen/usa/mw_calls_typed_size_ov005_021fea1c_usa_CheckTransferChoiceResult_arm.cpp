/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CheckTransferChoiceResult ov005_021fea1c_usa_CheckTransferChoiceResult
#define HandleTransferPromptChoiceState target_021fe940
#define PlaySoundEffectAlt target_02005bb0
#define ReadTransferSelectionAndReply target_021e5a34
#define IsTransferChannelIdle target_021ff5a0
#define HasTransferChannelResult target_0201dc60
#define ConfigureTransferPrompt target_021fff34
#define SetTransferChannelByte target_0220137c
#define RegisterTransferChannelItem target_021e9e20
#define RequestTransferChannelItem target_021ff748
#define SetTransferChoiceFlags target_0201de60
#define UpdateTransferChannelInfo target_021ff8f0
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern u8 *target_021a2b34;
extern MemberCallbackRecord target_02204fa0[], target_020bfc00;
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

extern "C" int CheckTransferChoiceResult(u8 *s, int close,
                                                            int mode,
                                                            int check) {
  if (HandleTransferPromptChoiceState(s, 1, mode, check)) {
    if (check) {
      int state = ReadTransferSelectionAndReply(*(u8 **)(s + 0x28e7c), 1);
      if (state == 3)
        return 1;
      if (state == 4) {
        if (close) {
          PlaySoundEffectAlt(s + 0x4bb80, 15);
          MemberCallbackRecord action = target_02204fa0[39];
          action.encodedThisAdjustment -= 112;
          *(MemberCallbackRecord *)(s + 0x158) = action;
          *(MemberCallbackRecord *)(s + 0x2588) = target_020bfc00;
        } else
          return 1;
      }
    } else
      return 1;
  }
  return 0;
}
