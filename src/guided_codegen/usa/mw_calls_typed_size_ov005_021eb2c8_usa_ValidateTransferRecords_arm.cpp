#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_02204fa0[];
}
struct Entry {
  signed char tag;
  u8 prefix[5], body[170];
};
extern "C" {
extern u8 *target_021a2b90;
int target_020263b8(), target_021deaa8(Entry *, u8 *), target_021dea28(u8 *);
}
extern "C" {
extern u8 target_02203b74[];
void target_021f0c44(u8 *), target_020267b0(int, Entry *, u8 *, int);
}

extern "C" void ov005_021eb2c8_usa_ValidateTransferRecords(u8 *s) {
  int state = target_020263b8();
  int bad = 0;
  for (int i = 0; i < *(int *)(target_021a2b90 + 0x1738); i++) {
    Entry *entry = (Entry *)(target_021a2b90 + 0x173c) + i;
    Entry *saved = (Entry *)(target_021a2b90 + 0x1a64) + i;
    if (*(unsigned *)((u8 *)entry + 172) > 217) {
      bad = 1;
      break;
    }
    if (!target_021deaa8(entry, target_02203b74)) {
      bad = 1;
      break;
    }
    int lhs = target_021dea28((u8 *)entry + 2);
    int rhs = target_021dea28((u8 *)saved + 2);
    if (rhs != lhs) {
      bad = 1;
      break;
    }
  }
  if (bad)
    target_021f0c44(s);
  int index = *(int *)(target_021a2b90 + 0xf94);
  if (index < *(int *)(target_021a2b90 + 0x1738)) {
    target_020267b0(state, (Entry *)(target_021a2b90 + 0x173c) + index,
                    target_021a2b90 + 0x189c + index * 221, 217);
  }
  *(MemberCallbackRecord *)(s + 0x2588) = target_02204fa0[366];
}
