typedef unsigned char u8;
typedef unsigned short u16;
extern "C" {
extern u8 target_020c97d8[], target_021cad24[];
u16 *target_020059b4(u8 *);
int target_0203465c(int, int);
void target_021e1310(u8 *), target_02005ba4(u8 *, int);
}

extern "C" void ov027_021dfd40_usa_DragPlaybackPitchSlider(u8 *s, u8 *slider) {
  int delta = *target_020059b4(target_020c97d8) - (*(int *)(s + 0xd184));
  int x = (*(int *)(s + 0xd190)) + delta;
  if (x > 158)
    x = 158;
  if (x < 98)
    x = 98;
  if ((*(int *)(s + 0xd190)) < 126 && x > 128) {
    if (x < 140)
      x = 128 + (x - 128) / 4;
    else {
      (*(int *)(s + 0xd184)) = *target_020059b4(target_020c97d8);
      (*(int *)(s + 0xd190)) = x;
    }
  }
  if ((*(int *)(s + 0xd190)) > 130 && x < 128) {
    if (x > 116)
      x = 128 + (x - 128) / 4;
    else {
      (*(int *)(s + 0xd184)) = *target_020059b4(target_020c97d8);
      (*(int *)(s + 0xd190)) = x;
    }
  }
  *(short *)(slider + 20) = x;
  int prev = (*(int *)(s + 0xd1d0));
  if (x < 126)
    (*(int *)(s + 0xd1d0)) = (x - 126) / 2;
  else if (x > 130)
    (*(int *)(s + 0xd1d0)) = (x - 130) / 2;
  else
    (*(int *)(s + 0xd1d0)) = 0;
  if ((*(int *)(s + 0xd1d0)) < -12)
    (*(int *)(s + 0xd1d0)) = -12;
  if ((*(int *)(s + 0xd1d0)) > 12)
    (*(int *)(s + 0xd1d0)) = 12;
  int tempo = (*(u8 **)(target_021cad24 + 0xb2c))[257];
  *(int *)(s + 0xd1ac) = target_0203465c(tempo == -1 ? 120 : tempo * 10 + 60,
                                         (*(int *)(s + 0xd1d0)));
  target_021e1310(s);
  if (prev != (*(int *)(s + 0xd1d0)))
    target_02005ba4(s + 0xd154, 58);
}
