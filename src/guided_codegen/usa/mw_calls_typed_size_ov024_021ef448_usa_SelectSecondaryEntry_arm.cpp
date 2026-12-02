typedef unsigned char u8;
extern "C" {
struct LayerState {
  u8 reserved[16];
  unsigned primary;
  u8 reserved2[0x138 - 0x14];
  unsigned secondary;
};
extern u8 target_020c94f4[];
struct FlagRecord {
  char padding[0x138];
  volatile unsigned flags;
};
struct State {
  u8 padding[0x44768];
};
extern u8 target_021a0ae4[], target_021a0b34[];
extern int target_021efa44[], target_021ef9a8[], target_021ef924[],
    target_021f111c[];
void target_02008a28(int, int, int, int), target_01ff87cc(u8 *, int, int),
    target_02008fac(u8 *, int, u8 *);
}
extern "C" void ov024_021ef448_usa_SelectSecondaryEntry(u8 *state, int index) {
  if (index < 0) {
    ((FlagRecord *)target_020c94f4)->flags =
        ((FlagRecord *)target_020c94f4)->flags & ~2;
    return;
  }
  ((FlagRecord *)target_020c94f4)->flags =
      ((FlagRecord *)target_020c94f4)->flags | 2;
  target_01ff87cc(state + 0x44768 + target_021ef924[index] * 40, 37, 0);
  target_02008fac(target_021a0b34, 0, state + 0x44894 + index * 20);
}
