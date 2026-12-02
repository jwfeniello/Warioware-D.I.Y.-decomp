typedef unsigned char u8;
typedef unsigned long long u64;
extern "C" u64 target_02094654(), target_020b3f00(u64, u64);
extern "C" int target_0220e588(void *, int);
extern "C" void target_0220e770(void *, void *, int, int);
extern "C" u8 *target_0220c9b8(int);
extern "C" u8 target_020ba8c8[], target_020ba8d0[];
struct Flag {
  unsigned char unused : 7, visited : 1;
};
extern "C" void ov030_0220e124_usa_RestartSearch(int mode) {
  u8 *state = target_0220c9b8(16);
  switch (mode) {
  case 3:
    *(u64 *)(state + 0xcb0) = target_02094654();
    target_0220e770(target_020ba8c8, target_020ba8d0,
                    *(signed char *)(state + 0xd11), 0x200000);
    break;
  case 4: {
    *(u64 *)(state + 0xcb0) = target_02094654();
    int offset = state[0xd0f] * 0xc0;
    target_0220e770(state + 0x474 + offset, state + 0x47c + offset,
                    *(unsigned short *)(state + offset + 0x4a6) - 1, 0x300000);
    break;
  }
  case 5:
    *(u64 *)(state + 0xcb0) = target_02094654();
    target_0220e770(target_020ba8c8, state + 0x304 + state[0xd0f] * 36,
                    *(signed char *)(state + 0xd11), 0x300000);
    break;
  }
}
