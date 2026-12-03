typedef unsigned char u8;
typedef unsigned short u16;
struct Flags {
  u8 low : 3, enabled : 1, rest : 4;
};
extern "C" {
extern u8 target_021cad24[];
extern int target_021a2c98;
int target_02031188(u8 *, int);
int target_02031200(u8 *, int, int);
long long target_020b3f68(int, int);
void target_02011960(u8 *, int, int), target_0200ea20(u8 *, int),
    target_0200aa2c(u8 *, short);
}

extern "C" void ov012_021e85ec_usa_UpdateObjectCapacityDigits(u8 *scene) {
  int count;
  int i;
  u8 **owner;
  owner = (u8 **)(target_021cad24 + 0xb2c);
  count = target_02031188(*owner, target_021a2c98);
  if (((Flags *)(scene + 0x63ec))->enabled) {
    count = 0;
    for (i = 0; i < 4; i++)
      if ((scene + i)[0x1e828])
        count += target_02031200(*owner, target_021a2c98, i);
  }
  target_02011960(scene + 0xd134, 0, ((Flags *)(scene + 0x63ec))->enabled != 0);
  if (!((Flags *)(scene + 0x63ec))->enabled && !count)
    count = *(int *)(scene + 0x1e814);
  target_0200ea20(scene + 53556, count ? 1 : 0);
  target_0200ea20(scene + 53924, count ? 1 : 0);
  target_0200ea20(scene + 54292, count ? 1 : 0);
  target_0200ea20(scene + 54660, count ? 1 : 0);
  if (!count)
    return;
  target_0200aa2c(scene + 54124,
                  (short)((int)(target_020b3f68(count, 10) >> 32) + 147));
  target_0200aa2c(
      scene + 54492,
      (short)((int)(target_020b3f68((int)target_020b3f68(count, 10), 10) >>
                    32) +
              147));
  target_0200aa2c(
      scene + 54860,
      (short)((int)(target_020b3f68((int)target_020b3f68(count, 100), 10) >>
                    32) +
              147));
  target_0200ea20(scene + 0xd2a4, 1);
  target_0200ea20(scene + 0xd414, count >= 10);
  target_0200ea20(scene + 0xd584, count >= 100);
}
