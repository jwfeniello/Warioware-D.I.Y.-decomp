typedef unsigned char u8;
typedef unsigned long long u64;
extern "C" u64 target_02094654(), target_020b3f00(u64, u64);
extern "C" int target_0220e588(void *, int), target_0220e0bc(int);
extern "C" void target_0220e770(void *, void *, int, int);
extern "C" u8 target_020ba8c8[], target_020ba8d0[];
extern "C" int ov030_0220e254_usa_SearchAround(u8 *state) {
  if (target_020b3f00((target_02094654() - *(u64 *)(state + 0xcb0)) << 6,
                      0x82ea) >= 300) {
    *(signed char *)(state + 0xd11) += 2;
    if (*(signed char *)(state + 0xd11) >= 13)
      return target_0220e588(state, 3);
    *(u64 *)(state + 0xcb0) = target_02094654();
    target_0220e770(target_020ba8c8, target_020ba8d0,
                    *(signed char *)(state + 0xd11), 0x200000);
  }
  return 3;
}
