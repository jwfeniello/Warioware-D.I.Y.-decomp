
typedef unsigned char u8;
struct Display {
  u8 p[16];
  unsigned primary;
  u8 p2[0x124];
  unsigned secondary;
};
extern "C" {
extern Display target_020c94f4;
extern int target_021efa44[], target_021f111c[];
extern u8 target_021a0af8[];
void target_02008a28(int, int, int, int), target_02008fac(u8 *, int, u8 *);
}
extern "C" void ov024_021ef200_usa_SetPrimarySceneVariant(u8 *scene,
                                                          int frame) {
  if (!frame)
    frame += *(int *)(scene + 0x4475c);
  if (frame >= 21 && frame <= 25)
    frame += 5 * *(int *)(scene + 0x4475c);
  if (*(int *)(scene + 0x44760) != -1 && *(int *)(scene + 0x44760) == frame)
    return;
  if (frame < 0) {
    target_020c94f4.primary &= ~4;
    *(int *)(scene + 0x44760) = -1;
    return;
  }
  target_020c94f4.primary |= 4;
  target_02008a28(22, target_021f111c[target_021efa44[frame]], 0, 1);
  target_02008fac(target_021a0af8, 0, scene + 271188 + frame * 20);
  *(int *)(scene + 0x44760) = frame;
}
