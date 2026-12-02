#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_02204fa0[], target_02205fa0[],
    target_02205e38;
void target_021fff34(u8 *, int, int, MemberCallbackRecord),
    target_021fc26c(u8 *, MemberCallbackRecord),
    target_021fcb2c(u8 *, int, u8 *, u8 *),
    target_020386ec(u8 *, u8 *, MemberCallbackRecord),
    target_02005ba4(u8 *, int), target_021ff748(u8 *, u8),
    target_021ff5e0(u8 *, int, u8 *, int);
u8 *target_021fc8ec(u8 *, int);
}
struct Entry {
  signed char tag;
  u8 prefix[5], body[170];
};
extern "C" {
extern u8 *target_021a2b90;
extern u8 target_02203bb0[], target_02203bc8[], target_02203bf8[];
int target_020263b8(), target_021deaa8(Entry *, u8 *), target_021dea28(u8 *),
    target_022015a0(u8 *, Entry *), target_022016b0(u8 *, Entry *);
void target_020956d8(Entry *, Entry *, int), target_021f0938(u8 *, int),
    target_021f0a5c(u8 *, int), target_021f0cb0(u8 *, int, int),
    target_021eb1cc(u8 *);
}

extern "C" void ov005_021eb00c_usa_ReadTaggedTransferRecords(u8 *s) {
  target_020263b8();
  int count = *(int *)(target_021a2b90 + 0x1044);
  int selected = 0;
  for (int i = 0; i < count; i++) {
    Entry *entry = ((Entry *)(target_021a2b90 + 0x1048)) + i;
    switch (entry->tag) {
    case 'W':
      if (target_021deaa8(entry, target_02203bb0)) {
        target_020956d8(entry, ((Entry *)(target_021a2b90 + 5584)), 176);
        target_021f0938(
            s, target_021dea28(((Entry *)(target_021a2b90 + 5584))->body));
      }
      break;
    case 'F':
      if (target_021deaa8(entry, target_02203bc8)) {
        target_020956d8(entry, ((Entry *)(target_021a2b90 + 5768)), 176);
        target_021f0a5c(
            s, target_021dea28(((Entry *)(target_021a2b90 + 5768))->body));
      }
      break;
    case 'T':
      if (selected < 2 && target_021deaa8(entry, target_02203bf8) &&
          target_022015a0(s, entry) && target_022016b0(s, entry)) {
        target_020956d8(
            entry, (((Entry *)(target_021a2b90 + 0x1a64)) + selected), 176);
        target_021f0cb0(
            s, selected,
            target_021dea28(
                (((Entry *)(target_021a2b90 + 0x1a64)) + selected)->body));
        *(int *)(target_021a2b90 + 0x1738) = ++selected;
      }
      break;
    }
  }
  target_021eb1cc(s);
}
