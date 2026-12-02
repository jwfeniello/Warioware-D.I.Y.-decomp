#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_02204fa0[], target_02205fa0[],
    target_02205e38;
void target_021fff34(u8 *, int, int, MemberCallbackRecord),
    target_021fc26c(u8 *, MemberCallbackRecord),
    target_021fcb2c(u8 *, int, u8 *, u8 *),
    target_020386ec(u8 *, u8 *, MemberCallbackRecord),
    target_02005ba4(u8 *, int), target_021ff748(u8 *, u8),
    target_021ff5e0(u8 *, int, u8 *, int);
u8 *target_021fc8ec(u8 *, int);
}
extern "C" {
int target_020263b8(), target_02026514(int), target_02026504(int),
    target_02026524(int), target_02200328(int);
extern u8 target_02208450[], target_022082b0[];
void target_021fc004(u8 *, int, MemberCallbackRecord), target_0200c034(u8 *),
    target_0200c05c(u8 *), target_0200c250(u8 *, int, u8 *),
    target_0200c084(u8 *, int), target_020ab05c(u8 *, int, u8 *, ...),
    target_021fb020(u8 *), target_022003f0(u8 *), target_02005bb0(u8 *, int);
}

extern "C" void
ov005_02200164_usa_ShowMenuStatusDetails(u8 *s, MemberCallbackRecord action) {
  int state = target_020263b8();
  target_021fc004(s, 0, target_020bfc00);
  int code = target_02026514(state);
  u8 msg[76];
  target_0200c034(msg);
  int modal = target_02200328(target_02026504(state));
  if (code) {
    u8 digits[16];
    target_020ab05c(digits, 16, target_02208450, code);
    digits[15] = 0;
    target_0200c250(msg, 6, digits);
    target_0200c084(msg, target_0200c3cc(target_021a2760, 0x7006d));
    target_0200c250(s + 0x28cc8, 0, *(u8 **)(msg + 4));
  } else
    target_0200c250(s + 0x28cc8, 0, target_022082b0);
  target_0200c084(
      s + 0x28cc8,
      target_0200c3cc(target_021a2760, 0x7005d + target_02026524(state)));
  int message = *(int *)(s + 0x28ccc);
  u8 *window = modal ? 0 : s + 0x28610;
  u8 *style = s + 0x28b60;
  target_021fcb2c(s, message, window, style);
  if (modal)
    target_020386ec(s, 0, target_020bfc00);
  else {
    MemberCallbackRecord cb = action;
    cb.encodedThisAdjustment -= 112;
    target_02038514(s, cb, target_020bfc00);
  }
  target_0200c05c(msg);
  target_021fb020(s);
  target_022003f0(s);
  target_02005bb0(s + 0x4bb80, 15);
}
