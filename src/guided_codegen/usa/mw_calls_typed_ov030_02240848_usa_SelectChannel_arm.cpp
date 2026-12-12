/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectChannel ov030_02240848_usa_SelectChannel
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
extern "C" u8 target_022557c4[];
extern "C" short SelectChannel(unsigned short mask) {
  short last = 0;
  unsigned short count = 0;
  for (short i = 0; i < 16; i++) {
    if (mask & (1 << i)) {
      last = i + 1;
      ++count;
    }
  }
  if (count <= 1)
    return last;
  *(unsigned *)(*(u8 **)(target_022557c4 + 4) + 0x58) =
      *(unsigned *)(*(u8 **)(target_022557c4 + 4) + 0x58) * 0x10dcd + 12345;
  unsigned short skip =
      (count * (*(unsigned *)(*(u8 **)(target_022557c4 + 4) + 0x58) & 255)) >>
      8;
  for (short i = 0; i < 16; mask >>= 1, i++) {
    if (mask & 1) {
      if (!skip)
        return i + 1;
      --skip;
    }
  }
  return 0;
}
