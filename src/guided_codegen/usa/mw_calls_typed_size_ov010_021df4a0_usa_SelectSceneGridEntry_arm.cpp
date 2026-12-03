#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
typedef MemberCallbackRecord CB;
extern "C" {
extern CB target_021e1920[];
extern u8 target_021a5955[], target_021cad24[];
void target_02005ba4(u8 *, int), target_0200f084(u8 *, short, short, int, int),
    target_0200ea20(u8 *, int), target_0200d814(u8 *),
    target_0200d75c(u8 *, unsigned short, short, short, short, int);
int target_021dffe4(u8 *, int);
}

extern "C" void ov010_021df4a0_usa_SelectSceneGridEntry(u8 *s, u8 *w) {
  int index = w[188];
  if (index == (*(int *)(s + 0x27314)))
    return;
  (*(int *)(s + 0x27314)) = index;
  target_02005ba4(s + 0x120, 14);
  target_0200f084(s + 0x1129c, *(short *)(w + 20), *(short *)(w + 22), 8, 4);
  target_0200ea20(s + 0x5b34, 0);
  target_0200ea20(s + 0x5ca4, 0);
  target_0200ea20(s + 0x5e14, 0);
  target_0200ea20(s + 0x5f84, 0);
  target_0200ea20(s + 0x60f4, 0);
  target_0200ea20(s + 0x6264, 0);
  target_0200ea20(s + 0x63d4, 0);
  target_0200d814(s + 0x59e8);
  target_0200d75c(s + 0x59e8, 0, 37, 0, 0, 0);
  target_0200d75c(s + 0x59e8, 14, -1, 0, 0, 0);
  s[0x59f0] &= ~2;
  CB cb = target_021e1920[20];
  cb.encodedThisAdjustment -= 112;
  *(CB *)(s + 0x5a78) = cb;
  if (target_021dffe4(s, (*(int *)(s + 0x27314)))) {
    u8 *states = (u8 *)target_021a5955;
    if (((u8 *)states)[(*(int *)(s + 0x27314))] == 1)
      ((u8 *)states)[(*(int *)(s + 0x27314))] = 2;
    if (((u8 *)states)[(*(int *)(s + 0x27314))] == 3)
      ((u8 *)states)[(*(int *)(s + 0x27314))] = 4;
    if (((u8 *)states)[(*(int *)(s + 0x27314))] == 5)
      ((u8 *)states)[(*(int *)(s + 0x27314))] = 6;
    target_021cad24[0xb08] = 1;
  }
}
