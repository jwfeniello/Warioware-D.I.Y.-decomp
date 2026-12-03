typedef unsigned char u8;
extern "C" {
struct LayerState {
  u8 reserved[16];
  unsigned primary;
  u8 reserved2[0x138 - 0x14];
  unsigned secondary;
};
extern LayerState target_020c94f4;
extern u8 target_021a0ae4[], target_021a0b34[];
const int extern target_021ef9a8[];
int extern target_021f111c[];
void target_02008a28(int, int, int, int), target_01ff87cc(u8 *, int, int),
    target_02008fac(u8 *, int, u8 *);
}

extern "C" void ov024_021ef180_usa_SelectLowerBackgroundLayer(u8 *state,
                                                              int index) {
  if (index < 0) {
    target_020c94f4.secondary &= ~2;
    return;
  }
  target_020c94f4.secondary |= 2;
  target_02008a28(37, target_021f111c[target_021ef9a8[index]], 0, 1);
  target_02008fac(target_021a0b34, 0, state + 0x42750 + index * 20);
}
