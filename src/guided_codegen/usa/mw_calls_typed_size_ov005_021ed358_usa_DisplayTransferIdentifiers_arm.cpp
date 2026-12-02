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
typedef void (*Draw)(u8 *, int, int, int, int, int);
extern "C" {
extern int target_021a2b80, target_021a2bd0, target_021a2bd8;
extern u8 target_020c975c[], target_02208460[];
extern MemberCallbackRecord target_02205990;
int target_021fc1d8(u8 *), target_02202b90(u8 *),
    target_022005a0(u8 *, MemberCallbackRecord, MemberCallbackRecord);
u8 *target_021ed528(u8 *, int, int);
void target_020b68d0(u8 *, int), target_020ab05c(u8 *, int, u8 *, ...),
    target_02201974(u8 *, u8 *, int, int, int, int),
    target_01ff87cc(u8 *, int, int);
}

extern "C" void ov005_021ed358_usa_DisplayTransferIdentifiers(u8 *s) {
  int b;
  if (!target_021fc1d8(s))
    return;
  if (target_02202b90(s)) {
    u8 *entry = target_021ed528(s, target_021a2b80, target_021a2bd0);
    if (target_021a2bd8 && *(int *)(entry + 8) &&
        ((target_020c975c[0x78] ? *(int *)(target_020c975c + 4) : 0) & 0x784) &&
        (target_020c975c[0x78] ? *(int *)target_020c975c : 0) == 0x784) {
      u8 text[24];
      target_020b68d0(text, 24);
      int a, ah, al, bh, bl;
      a = *(int *)(entry + 4);
      b = *(int *)(entry + 16);
      ah = a / 100000;
      al = a % 100000;
      bh = b / 100000;
      bl = b % 100000;
      target_020ab05c(text, 24, target_02208460, ah, al, bh, bl);
      text[23] = 0;
      (*(Draw **)(s + 0x28c14))[2](s + 0x28c00, 0, 96, 0, 160, 16);
      target_02201974(s, text, 252, 4, 32, 1);
      target_01ff87cc(s + 0x28bd8, 22, 32);
    }
  }
  if (target_022005a0(s, target_02205990, target_020bfc00))
    return;
}
