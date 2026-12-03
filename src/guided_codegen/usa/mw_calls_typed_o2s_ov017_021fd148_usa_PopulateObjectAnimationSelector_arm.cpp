#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern int target_021a2ba4, target_021a2ba0, target_021a2c64;
extern u8 *target_021cb850;
extern u8 target_02206ca4[], target_021a0ad0[], target_02206dac[],
    target_021a0b0c[];
extern MemberCallbackRecord target_02205524[];
int target_02030fec(u8 *, int), target_02031458(u8 *, int, int),
    target_0200aa84(u8 *), target_02031498(u8 *, int, int, int),
    target_021ff7f0(u8 *, int, int);
u8 *target_02031018(u8 *, int, int);
void target_01ff81c4(u8 *), target_02035d60(u8 *, int),
    target_0200aa2c(u8 *, short), target_02011960(u8 *, int, int),
    target_01ff8bc4(u8 *, int), target_01ff8398(u8 *, int),
    target_020086d8(int, u8 *, int, int), target_020376c4(u8 *, u8 *, int),
    target_0200ea20(u8 *, int), target_0200ef78(u8 *, u8 *),
    target_0200136c(u8 *), target_02009380(u8 *, u8 *, int, int),
    target_02008e20(u8 *, int), target_021fe400(u8 *),
    target_0200f144(u8 *, u8 *, int, int), target_01ff81fc(u8 *);
}
struct Sprite {
  u8 body[0x164];
  unsigned short tile : 12;
  unsigned short palette : 4;
  u8 tail[10];
};
extern "C" u8 target_021cad24[];

extern "C" {
extern unsigned char target_021cad24[], target_021a2d24[];
}

extern "C" void
ov017_021fd148_usa_PopulateObjectAnimationSelector(u8 *s, int object,
                                                   int selected) {
  unsigned char **activeRecord = (unsigned char **)(target_021cad24 + 0xb2c);
  target_021a2ba4 = object;
  *(int *)(s + 0xfbd0) = selected;
  int style = target_02030fec((*activeRecord), target_021a2ba4);
  u8 image[40];
  target_01ff81c4(image);
  target_02035d60(image, style);
  int i = 0;
  do {
    int count = target_02031458((*activeRecord), target_021a2ba4, i);
    u8 *bank = s + 0x3688;
    u8 *icon = bank + (24 + i) * 0x170;
    u8 *button = bank + (20 + i) * 0x170;
    u8 *frames = (u8 *)(((Sprite *)bank) + 4 * i);
    if (count) {
      if (*(int *)(s + 0xfbd0) == -1)
        *(int *)(s + 0xfbd0) = i;
      if (target_021a2ba0 == -1)
        target_021a2ba0 = i;
    }
    target_0200aa2c(button + 0xc8, (short)(style + 0x52));
    {
      int j = 0;
      do {
        target_02011960(frames + j * 0x170, 0, j < count ? 0 : 8);
      } while (++j < 4);
    }
    if (count) {
      target_0200aa2c(icon + 0xc8, (short)(i + 0xa5));
      MemberCallbackRecord cb = target_02205524[24];
      cb.encodedThisAdjustment -= 112;
      *(MemberCallbackRecord *)(button + 0x6c) = cb;
      unsigned short tile = target_0200aa84(icon + 0xc8);
      if (count)
        target_01ff8bc4(
            image, target_02031498((*activeRecord), target_021a2ba4, i, 0));
      else
        target_01ff8398(image, 0);
      target_020086d8(24, *(u8 **)(image + 4), tile * 128, *(int *)(image + 8));
    } else if (target_021ff7f0(s, target_021a2c64, i)) {
      target_0200aa2c(icon + 0xc8, (short)(style + 0x56));
      *(MemberCallbackRecord *)(button + 0x6c) = target_020bfc00;
    } else {
      target_0200aa2c(icon + 0xc8, (short)(style + 0x64));
      MemberCallbackRecord cb = target_02205524[52];
      cb.encodedThisAdjustment -= 112;
      *(MemberCallbackRecord *)(button + 0x6c) = cb;
    }
    {
      int j = 0;
      do {
        ((Sprite *)(frames + j * 0x170))->palette = 0;
      } while (++j < 4);
    }
    ((Sprite *)(button))->palette = 0;
    ((Sprite *)(icon))->palette = 0;
    u8 *name = count ? target_02031018((*activeRecord), target_021a2ba4, i)
                     : (u8 *)target_0200c3cc(target_021a2760, 36);
    target_020376c4(s + 0x3688 + (28 + i) * 0x170, name, 1);
  } while (++i < 4);
  target_0200ea20(s + 0x6488, *(int *)(s + 0xfbd0) != -1);
  target_0200ea20(s + 0x65f8, *(int *)(s + 0xfbd0) != -1);
  if (*(int *)(s + 0xfbd0) != -1) {
    u8 *button = s + 0x3688 + (20 + *(int *)(s + 0xfbd0)) * 0x170;
    target_0200ef78(s + 0x6488, button);
    target_0200ef78(s + 0x65f8, button);
  }
  target_0200136c(target_02206ca4);
  target_02009380(target_021a0ad0, target_02206dac, 0, 0);
  target_02008e20(target_021a0b0c, 0);
  target_021fe400(s);
  u8 *active = s + 0x3688 + (20 + *(int *)(s + 0xfbd0)) * 0x170;
  target_0200f144(s + 0x6488, active, 8, 4);
  target_0200f144(s + 0x65f8, active, 8, 4);
  target_01ff81fc(image);
}
