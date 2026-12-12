/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateTransferConnectionActions ov005_021ffc6c_usa_UpdateTransferConnectionActions
#define gNoCallback target_020bfc00
#define IsChannelIdle target_0201dc28
#define HasTransferField0C target_0201daf4
#define IsTransferIdleFlagClear target_0220286c
#define IsTransferWidgetActive target_02202b54
#define IsTransferWidgetInactive target_02202b90
#define GetTransferStateByte target_0201dc54
#define GetTransferChannelStatus target_021ff998
#define DrainChannelAndReset target_0201db08
#define SetTransferPromptCallback target_021fc004
#define HideTransferPromptControls target_020387d4
#define ShowTransferErrorDialog target_021ffddc
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
struct Screen;
typedef void (Screen::*Action)();
extern "C" {
extern Action gNoCallback;
extern MemberCallbackRecord target_02204fa0[];
extern u8 *target_021a2b34;
int IsChannelIdle(u8 *), HasTransferField0C(u8 *), IsTransferIdleFlagClear(u8 *),
    IsTransferWidgetActive(u8 *), IsTransferWidgetInactive(u8 *), GetTransferStateByte(u8 *),
    GetTransferChannelStatus(u8 *);
void DrainChannelAndReset(u8 *), SetTransferPromptCallback(u8 *, int, Action),
    HideTransferPromptControls(u8 *), ShowTransferErrorDialog(u8 *);
}

extern "C" void UpdateTransferConnectionActions(u8 *s) {
  int first, second;
  u8 *connection = target_021a2b34;
  if (!**(u8 **)(s + 0x28e7c) && IsChannelIdle(connection)) {
    int idle = !HasTransferField0C(connection);
    if (!idle)
      DrainChannelAndReset(connection);
  }
  if (s[0x28e81] && !s[0x28e8d] && IsTransferIdleFlagClear(s) &&
      !*(int *)(s + 0x2544)) {
    first = IsTransferWidgetActive(s);
    second = IsTransferWidgetInactive(s);
    if (first == 0 && second == 0)
      return;
    if (!GetTransferStateByte(connection)) {
      int valid = GetTransferChannelStatus(s) >= 0;
      if (valid) {
        SetTransferPromptCallback(s, 0, gNoCallback);
        s[0x264c] &= ~0x80;
        if (first) {
          MemberCallbackRecord cb = target_02204fa0[34];
          cb.encodedThisAdjustment -= 112;
          *(MemberCallbackRecord *)(s + 0x158) = cb;
          HideTransferPromptControls(s);
          s[0x28e8d] = 1;
        } else if (second)
          ShowTransferErrorDialog(s);
      }
    }
  }
}
