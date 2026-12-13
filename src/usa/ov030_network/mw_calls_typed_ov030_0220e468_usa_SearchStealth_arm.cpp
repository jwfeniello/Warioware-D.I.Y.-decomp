/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SearchStealth ov030_0220e468_usa_SearchStealth
#define OS_GetTick target_02094654
#define UnsignedLongLongDivide target_020b3f00
/* NAMES END */
typedef unsigned char u8;
typedef unsigned long long u64;
extern "C" u64 OS_GetTick(), UnsignedLongLongDivide(u64, u64);
extern "C" int target_0220e588(void *, int), target_0220e0bc(int);
extern "C" void target_0220e770(void *, void *, int, int);
extern "C" u8 target_020ba8c8[], target_020ba8d0[];
struct ChannelFlags {
  unsigned char mode : 4, other : 4;
};
extern "C" int SearchStealth(u8 *state) {
  if (UnsignedLongLongDivide((OS_GetTick() - *(u64 *)(state + 0xcb0)) << 6,
                      0x82ea) >= 150 ||
      ((ChannelFlags *)(state + state[0xd0f] * 36 + 0x300))->mode == 1) {
    ((ChannelFlags *)(state + 0x300 + state[0xd0f] * 36))->mode = 0;
    ++state[0xd0f];
    if (state[0xd10] <= state[0xd0f]) {
      ++state[0xd15];
      state[0xd0f] = 0;
      state[0xd11] = target_0220e0bc(state[0xd15]);
    }
    if (*(signed char *)(state + 0xd11) < 0) {
      state[0xd15] = 0;
      return target_0220e588(state, 5);
    }
    {
      *(u64 *)(state + 0xcb0) = OS_GetTick();
      target_0220e770(target_020ba8c8, state + 0x304 + state[0xd0f] * 36,
                      *(signed char *)(state + 0xd11), 0x300000);
    }
  }
  return 5;
}
