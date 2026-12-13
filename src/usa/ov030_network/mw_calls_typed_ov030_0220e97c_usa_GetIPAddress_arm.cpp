/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetIPAddress ov030_0220e97c_usa_GetIPAddress
#define OS_GetTick target_02094654
#define UnsignedLongLongDivide target_020b3f00
/* NAMES END */
typedef unsigned char u8;
typedef unsigned long long u64;
extern "C" int target_0207a970();
extern "C" void target_0220ec50(void *);
extern "C" u64 OS_GetTick(), UnsignedLongLongDivide(u64, u64);
struct Flags {
  unsigned char low : 4, mode : 2, high : 2;
};
extern "C" int GetIPAddress(u8 *state) {
  if (target_0207a970()) {
    target_0220ec50(state);
    return ((Flags *)(state + 0xd0c))->mode == 1 ? 15 : 13;
  }
  u64 time = OS_GetTick() - *(u64 *)(state + 0xcb0);
  if (UnsignedLongLongDivide(time << 6, 0x1ff6210) < 10)
    return 12;
  *(u8 *)(state + state[0xd13] * 4 + 0x444) = 1;
  return 11;
}
