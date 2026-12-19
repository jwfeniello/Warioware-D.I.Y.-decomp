/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestartSearch ov030_0220e124_usa_RestartSearch
#define OS_GetTick target_02094654
#define DWCi_AC_GetMemPtr target_0220c9b8
#define UnsignedLongLongDivide target_020b3f00
/* NAMES END */
typedef unsigned char u8;
typedef unsigned long long u64;
extern "C" u64 OS_GetTick(), UnsignedLongLongDivide(u64, u64);
extern "C" void target_0220e770(void *, void *, int, int);
extern "C" u8 *DWCi_AC_GetMemPtr(int);
extern "C" u8 target_020ba8c8[], target_020ba8d0[];
extern "C" void RestartSearch(int mode) {
  u8 *state = DWCi_AC_GetMemPtr(16);
  switch (mode) {
  case 3:
    *(u64 *)(state + 0xcb0) = OS_GetTick();
    target_0220e770(target_020ba8c8, target_020ba8d0,
                    *(signed char *)(state + 0xd11), 0x200000);
    break;
  case 4: {
    *(u64 *)(state + 0xcb0) = OS_GetTick();
    int offset = state[0xd0f] * 0xc0;
    target_0220e770(state + 0x474 + offset, state + 0x47c + offset,
                    *(unsigned short *)(state + offset + 0x4a6) - 1, 0x300000);
    break;
  }
  case 5:
    *(u64 *)(state + 0xcb0) = OS_GetTick();
    target_0220e770(target_020ba8c8, state + 0x304 + state[0xd0f] * 36,
                    *(signed char *)(state + 0xd11), 0x300000);
    break;
  }
}
