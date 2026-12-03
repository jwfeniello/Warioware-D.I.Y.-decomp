#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
struct Widget {
  u8 pad[108];
  MemberCallbackRecord cb;
  u8 pad2[84], image[156];
  unsigned short flags;
  u8 rest[10];
};
struct Active {
  u8 bit : 1, pad : 7;
};
extern "C" {
extern u8 target_021cad24[];
extern int target_021a2ba4;
extern MemberCallbackRecord target_02205524[], target_020bfc00;
u8 target_02030fec(u8 *, int);
int target_02031458(u8 *, int, int);
void target_0200aa2c(u8 *, short), target_02011960(Widget *, int, int),
    target_0200ea20(u8 *, int), target_0200e460(u8 *);
}

extern "C" void ov017_021fecd4_usa_ConfigureObjectFrameGrid(u8 *scene) {
  int size;
  int i;
  u8 **owner;
  owner = (u8 **)(target_021cad24 + 0xb2c);
  size = target_02030fec(*owner, target_021a2ba4);
  for (i = 0; i < 4; i++) {
    int frames = target_02031458(*owner, target_021a2ba4, i);
    Widget *icon = ((Widget *)(scene + 0x3688)) + (i + 24);
    Widget *button = ((Widget *)(scene + 0x3688)) + (i + 20);
    Widget *grid = ((Widget *)(scene + 0x3688)) + i * 4;
    if (frames) {
      target_0200aa2c(icon->image, i + 165);
      button->flags &= ~0xf000;
      MemberCallbackRecord cb = target_02205524[100];
      cb.encodedThisAdjustment -= 112;
      button->cb = cb;
      for (int j = 0; j < 4; j++)
        target_02011960(grid + j, 0, j < frames ? 0 : 8);
    } else {
      target_0200aa2c(icon->image, size + 86);
      button->flags = (button->flags & ~0xf000) | 0x2000;
      button->cb = target_020bfc00;
      for (int j = 0; j < 4; j++)
        target_02011960(grid + j, 0, 8);
    }
  }
  target_0200ea20(scene + 0x3160, 1);
  target_0200ea20(scene + 0x3440, 1);
  ((Active *)(scene + 10108))->bit = 0;
  ((Active *)(scene + 10476))->bit = 0;
  ((Active *)(scene + 10844))->bit = 0;
  ((Active *)(scene + 11212))->bit = 0;
  ((Active *)(scene + 11580))->bit = 0;
  ((Active *)(scene + 11948))->bit = 0;
  ((Active *)(scene + 12316))->bit = 0;
  ((Active *)(scene + 12684))->bit = 1;
  ((Active *)(scene + 13052))->bit = 0;
  ((Active *)(scene + 13420))->bit = 1;
  target_0200e460(scene + 0x3160);
  target_0200e460(scene + 0x3440);
}
