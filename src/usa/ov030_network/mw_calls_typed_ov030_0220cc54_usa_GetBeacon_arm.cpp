/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetBeacon ov030_0220cc54_usa_GetBeacon
#define CompareList target_0220ce54
#define DWCi_AC_GetMemPtr target_0220c9b8
/* NAMES END */
typedef unsigned char u8;
extern "C" u8 *DWCi_AC_GetMemPtr(int);
extern "C" void target_0220e088(int), target_0220d0e0(int, void *);
extern "C" int target_0220ca70(), CompareList(u8 *, int, u8 *),
    target_0220ced0(u8 *, u8 *), target_0220cf60(int, u8 *, int, u8 *);
struct Flags {
  unsigned char mode : 4, unused : 4;
};
extern "C" void GetBeacon(u8 *beacon) {
  int result = -1;
  u8 channel;
  u8 *state = DWCi_AC_GetMemPtr(16);
  DWCi_AC_GetMemPtr(1)[11] = 1;
  switch (target_0220ca70()) {
  case 3:
    channel = state[0xd11];
    if (!*(unsigned short *)(beacon + 10) || !beacon[12]) {
      target_0220e088(*(unsigned short *)(beacon + 0x36));
    } else if (*(unsigned short *)(beacon + 10) == 1 && beacon[12] == 32) {
      target_0220e088(*(unsigned short *)(beacon + 0x36));
      result = CompareList(beacon, state[0xd10], state + 0x300);
    } else
      result = CompareList(beacon, state[0xd10], state + 0x300);
    break;
  case 4:
    channel = *(unsigned short *)(state + state[0xd0f] * 0xc0 + 0x4a6) - 1;
    result = target_0220ced0(beacon, state);
    if (result >= 0)
      (state + 0x447)[state[0xd0f] * 4] |= 0x80;
    break;
  case 5:
    channel = state[0xd11];
    result = CompareList(beacon, 1, state + 0x300 + state[0xd0f] * 36);
    if (result >= 0)
      ((Flags *)(state + 0x300 + state[0xd0f] * 36))->mode = 1;
    break;
  default:
    return;
  }
  if (result >= 0)
    target_0220d0e0(target_0220cf60(result, beacon, channel, state), state);
}
