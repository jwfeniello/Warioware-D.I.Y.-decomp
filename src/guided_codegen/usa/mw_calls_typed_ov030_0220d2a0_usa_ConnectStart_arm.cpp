typedef unsigned char u8;
typedef unsigned long long u64;
extern "C" u64 target_02094654(), target_020b3f00(u64, u64);
extern "C" int target_0220e588(void *, int), target_0220e0bc(int);
extern "C" void target_0220e770(void *, void *, int, int);
extern "C" u8 target_020ba8c8[], target_020ba8d0[];
extern "C" void target_0209561c(void *, int, int);
extern "C" int target_0220d4d4(void *), target_0220d6a8(void *, int, void *);
struct Bits {
  unsigned char a : 2, mode : 2, b : 4;
};
extern "C" int ov030_0220d2a0_usa_ConnectStart(u8 *state) {
  u8 *ap = state + 0x470 + state[0xd13] * 0xc0;
  state[0xd0d] = target_0220d4d4(state);
  target_0209561c(state + 0xcb8, 0, 0x52);
  if (target_0220d6a8(state, state[0xd0d], state + 0xcb8)) {
    ((Bits *)(state + 0xd0b))->mode = 1;
    if (((*(unsigned short *)(ap + 0x2c) >> 4) & 1) == 0) {
      (state + state[0xd13] * 4)[0x444] = 3;
      return 9;
    }
    if (state[0xd0d] == 6 && ap[0x15] == 0) {
      (state + state[0xd13] * 4)[0x444] = 3;
      return 9;
    }
  } else {
    ((Bits *)(state + 0xd0b))->mode = 0;
    if (((*(unsigned short *)(ap + 0x2c) >> 4) & 1) == 1) {
      (state + state[0xd13] * 4)[0x444] = 3;
      return 9;
    }
  }
  state[0xd15] = 0;
  state[0xd14] = 0;
  return 8;
}
