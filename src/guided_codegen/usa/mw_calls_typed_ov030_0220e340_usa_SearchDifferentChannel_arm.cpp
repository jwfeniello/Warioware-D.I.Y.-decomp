/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SearchDifferentChannel ov030_0220e340_usa_SearchDifferentChannel
#define OS_GetTick target_02094654
#define UnsignedLongLongDivide target_020b3f00
/* NAMES END */
typedef unsigned char u8;
typedef unsigned long long u64;
extern "C" u64 OS_GetTick(), UnsignedLongLongDivide(u64, u64);
extern "C" int target_0220e588(void *, int);
extern "C" void target_0220e770(void *, void *, int, int);
extern "C" u8 *target_0220c9b8(int);
extern "C" u8 target_020ba8c8[], target_020ba8d0[];
struct Flag {
  unsigned char unused : 7, visited : 1;
};
extern "C" int SearchDifferentChannel(u8 *state) {
  if (UnsignedLongLongDivide((OS_GetTick() - *(u64 *)(state + 0xcb0)) << 6,
                      0x82ea) >= 150 ||
      ((Flag *)(state + state[0xd0f] * 4 + 0x447))->visited == 1) {
    ((Flag *)(state + 0x447 + state[0xd0f] * 4))->visited = 1;
    while (state[0xd0f] < state[0xd12]) {
      if (!((Flag *)(state + state[0xd0f] * 4 + 0x447))->visited)
        break;
      ++state[0xd0f];
    }
    if (state[0xd12] <= state[0xd0f]) {
      state[0xd0f] = 0;
      return target_0220e588(state, 4);
    }
    *(u64 *)(state + 0xcb0) = OS_GetTick();
    int offset = state[0xd0f] * 0xc0;
    target_0220e770(state + 0x474 + offset, state + 0x47c + offset,
                    *(unsigned short *)(state + offset + 0x4a6) - 1, 0x300000);
  }
  return 4;
}
