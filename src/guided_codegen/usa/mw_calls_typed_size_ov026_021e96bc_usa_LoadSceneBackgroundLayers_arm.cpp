typedef unsigned char u8;
struct Palette {
  u8 data[12];
};
extern "C" {
extern Palette target_021a0a6c[];
extern u8 target_021eda88[], target_021edab8[], target_021a0af8[],
    target_021a0b48[];
extern int target_021ed4f4[], target_021ed59c[];
void target_0200136c(u8 *), target_02007a58(Palette *, u8 *, int),
    target_02008a28(int, int, int, int), target_02008fac(u8 *, int, u8 *);
int target_02007eb0(int);
}

extern "C" void ov026_021e96bc_usa_LoadSceneBackgroundLayers(u8 *s) {
  target_0200136c(target_021eda88);
  target_02007a58(target_021a0a6c + target_02007eb0(20), target_021edab8, 0);
  target_02007a58(target_021a0a6c + target_02007eb0(36), target_021edab8, 0);
  target_02008a28(
      22, *(int *)((u8 *)target_021ed4f4 + *(int *)(s + 0x43e54) * 28), 0, 1);
  target_02008fac(target_021a0af8, 0, s + 0x42334);
  target_02008a28(
      38, *(int *)((u8 *)target_021ed59c + *(int *)(s + 0x43e54) * 36), 0, 1);
  target_02008fac(target_021a0b48, 0, s + 0x423c0);
}
