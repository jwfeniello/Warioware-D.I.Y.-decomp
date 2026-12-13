/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateTransferChannelMode ov005_021fded0_usa_UpdateTransferChannelMode
#define gMpMgr target_021a2b34
#define gNoCallback target_020bfc00
#define GetTransferChannelMode target_0201dc78
#define GetChannelCurrentState target_0201e16c
#define ConfigureTransferPrompt target_021fff34
#define PlaySoundEffectAlt target_02005bb0
#define QueueTransferProfileName target_021ff878
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern u8 *gMpMgr;
extern MemberCallbackRecord target_02204fa0[], gNoCallback;
int GetTransferChannelMode(u8 *), GetChannelCurrentState(u8 *);
void ConfigureTransferPrompt(u8 *, int, int, MemberCallbackRecord),
    PlaySoundEffectAlt(u8 *, int), QueueTransferProfileName(u8 *);
}

extern "C" void UpdateTransferChannelMode(u8 *s) {
  u8 *channel = gMpMgr;
  int wait = 0;
  switch (GetTransferChannelMode(channel)) {
  case 0:
    break;
  case 2:
  case 3:
  case 4:
    wait = 1;
    break;
  default:
    ConfigureTransferPrompt(s, 1, 1, target_02204fa0[424]);
    return;
  }
  if (wait) {
    if (*(int *)(s + 0x2534) >= 60) {
      PlaySoundEffectAlt(s + 0x4bb80, 15);
      MemberCallbackRecord action = target_02204fa0[434];
      action.encodedThisAdjustment -= 112;
      *(MemberCallbackRecord *)(s + 0x158) = action;
      *(MemberCallbackRecord *)(s + 0x2588) = gNoCallback;
    }
  } else if (GetChannelCurrentState(channel)) {
    QueueTransferProfileName(s);
    *(MemberCallbackRecord *)(s + 0x2588) = target_02204fa0[439];
  }
}
