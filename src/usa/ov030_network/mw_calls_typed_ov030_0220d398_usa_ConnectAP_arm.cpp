/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConnectAP ov030_0220d398_usa_ConnectAP
#define WCM_GetPhase target_020856c0
#define WCM_ConnectAsync target_02085190
#define OS_GetTick target_02094654
/* NAMES END */
typedef unsigned char u8;
typedef unsigned long long u64;
extern "C" {
int WCM_GetPhase();
int target_0220d670(u8 *);
int target_0220d68c(u8 *);
void WCM_ConnectAsync(u8 *, u8 *, int);
u64 OS_GetTick();
}
extern "C" int ConnectAP(u8 *state) {
  int offset;
  u8 *base;
  int phase = WCM_GetPhase();
  base = state + 0x470;
  offset = state[0xd13] * 0xc0;
  if (phase == 3) {
    int flags = target_0220d670(state);
    if (++state[0xd15] > 3) {
      state[0xd15] = 0;
      (state + state[0xd13] * 4)[0x444] = 1;
      return 9;
    }
    if (state[0xd15] != 1) {
      if (state[0xd14] == 1) {
        state[0xd0b] &= ~12;
      } else if (state[0xd14] == 2) {
        state[0xd15] = 0;
        (state + state[0xd13] * 4)[0x444] = 3;
        return 9;
      } else if (state[0xd14] == 3) {
        state[0xd15] = 0;
        (state + state[0xd13] * 4)[0x444] = 4;
        return 9;
      } else if (state[0xd15] == 3) {
        state[0xd0b] &= ~12;
      }
    }
    WCM_ConnectAsync(base + offset, state + 0xcb8,
                    flags | target_0220d68c(state));
  } else if (phase == 9) {
    state[0xd15] = 0;
    *(u64 *)(state + 0xcb0) = OS_GetTick();
    return 10;
  }
  return 8;
}
