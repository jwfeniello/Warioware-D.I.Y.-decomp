typedef unsigned char u8;
extern "C" {
extern u8 target_020c94f4[], target_021a0af8[], target_021a0b48[];
extern void *target_021ed2e0[], *target_021ed2c8[];
extern const short target_021ec928[];
void target_0200ea20(void *, int), target_0200aa2c(void *, int),
    target_021eb9d0(void *), target_02008a28(int, void *, int, int),
    target_02008fac(void *, int, void *);
}
struct Position {
  short x, y;
};
static inline void setPosition(Position *p, short x, short y) {
  p->x = x;
  p->y = y;
}

extern "C" const short target_021eca24[];

extern "C" void ov026_021eb854_usa_UpdateStageScoreDigits(u8 *s, int score) {
  if (s[0x43e65]) {
    target_0200ea20(s + 0x425e4, 1);
    target_0200ea20(s + 0x42754, 0);
    target_0200ea20(s + 0x428c4, 0);
    short y = (short)target_021ec928[(*(int *)(s + 0x43E54))];
    *(short *)(s + 0x425f8) = 128;
    *(short *)(s + 0x425fa) = y;
    target_0200aa2c(s + 0x426ac, 30);
    return;
  }
  target_0200aa2c(s + 272044, (short)(((score / 100) % 10) +
                                      target_021eca24[*(int *)(s + 0x43e54)]));
  target_0200aa2c(s + 272412, (short)(((score / 10) % 10) +
                                      target_021eca24[*(int *)(s + 0x43e54)]));
  target_0200aa2c(s + 272780, (short)((score % 10) +
                                      target_021eca24[*(int *)(s + 0x43e54)]));
  target_021eb9d0(s);
}
