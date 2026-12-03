
typedef unsigned char u8;
extern "C" {
struct Display {
  u8 pad[16];
  unsigned primary;
  u8 p2[0x54];
  int priority;
  u8 p3[0xcc];
  unsigned secondary;
};
extern Display target_020c94f4;
void target_02008a28(int, int, int, int), target_02008fac(u8 *, int, u8 *);
void target_021ec804(u8 *);
extern int target_021ed4f4[][7], target_021ed59c[][9];
extern u8 target_021a0af8[], target_021a0b48[];
}
struct Icon {
  u8 data[200], animation[168];
};
extern "C" {
extern const short target_021ec9dc[], target_021ec91c[], target_021ec970[],
    target_021eca0c[];
extern u8 target_021eda88[], target_021eda94[], target_021a0a6c[];
void target_0200136c(u8 *), target_02007a58(u8 *, u8 *, int),
    target_021ebcac(u8 *), target_0200ea20(void *, int),
    target_0200aa2c(void *, short), target_0200aa6c(void *, short);
int target_02007eb0(int);
}

extern "C" void ov026_021ea388_usa_InitializeStagePlayerMarkers(u8 *s) {
  target_020c94f4.primary &= ~1;
  target_020c94f4.secondary &= ~1;
  target_020c94f4.primary |= 2;
  target_0200136c(target_021eda88);
  target_02007a58(target_021a0a6c + 12 * target_02007eb0(20), target_021eda94,
                  0);
  target_02007a58(target_021a0a6c + 12 * target_02007eb0(36), target_021eda94,
                  0);
  target_021ebcac(s);
  for (int i = 0; i < 4; ++i) {
    if (s[0x43e66])
      target_0200ea20(&((Icon *)(s + 0x42a34))[i], i < *(int *)(s + 0x411f4));
    target_0200aa2c(((Icon *)(s + 0x42a34))[i].animation,
                    target_021ec9dc[*(int *)(s + 0x43e54)]);
  }
  target_0200aa6c((((Icon *)(s + 0x42a34)))[*(int *)(s + 0x411f4)].animation,
                  (int)(target_021ec9dc[*(int *)(s + 0x43e54)] + 3));
  if (s[0x43e66])
    target_0200ea20(&(((Icon *)(s + 0x42a34)))[*(int *)(s + 0x411f4)], 1);
  target_0200aa2c(s + 0x4350c, target_021ec91c[*(int *)(s + 0x43e54)]);
  target_0200aa2c(s + 0x4367c, target_021ec970[*(int *)(s + 0x43e54)]);
  for (int j = 0; j < 2; ++j)
    target_0200aa2c(((Icon *)(s + 0x43724))[j].animation,
                    target_021eca0c[*(int *)(s + 0x43e54)] + 4);
  *(int *)(s + 0x43e60) = 0;
}
