/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ValidateTransferRecords ov005_021eb2c8_usa_ValidateTransferRecords
#define ParseTransferRecordNumber target_021dea28
#define GetTransferContext_020263b8 target_020263b8
#define MatchTransferRecordFormat target_021deaa8
#define ClearTransferRecordSlots target_021f0c44
#define SetTransferRequest16C target_020267b0
/* NAMES END */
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
int GetTransferContext_020263b8(), MatchTransferRecordFormat(Entry *, u8 *), ParseTransferRecordNumber(u8 *);
}
extern "C" {
extern u8 target_02203b74[];
void ClearTransferRecordSlots(u8 *), SetTransferRequest16C(int, Entry *, u8 *, int);
}

extern "C" void ValidateTransferRecords(u8 *s) {
  int state = GetTransferContext_020263b8();
  int bad = 0;
  for (int i = 0; i < *(int *)(target_021a2b90 + 0x1738); i++) {
    Entry *entry = (Entry *)(target_021a2b90 + 0x173c) + i;
    Entry *saved = (Entry *)(target_021a2b90 + 0x1a64) + i;
    if (*(unsigned *)((u8 *)entry + 172) > 217) {
      bad = 1;
      break;
    }
    if (!MatchTransferRecordFormat(entry, target_02203b74)) {
      bad = 1;
      break;
    }
    int lhs = ParseTransferRecordNumber((u8 *)entry + 2);
    int rhs = ParseTransferRecordNumber((u8 *)saved + 2);
    if (rhs != lhs) {
      bad = 1;
      break;
    }
  }
  if (bad)
    ClearTransferRecordSlots(s);
  int index = *(int *)(target_021a2b90 + 0xf94);
  if (index < *(int *)(target_021a2b90 + 0x1738)) {
    SetTransferRequest16C(state, (Entry *)(target_021a2b90 + 0x173c) + index,
                    target_021a2b90 + 0x189c + index * 221, 217);
  }
  *(MemberCallbackRecord *)(s + 0x2588) = target_02204fa0[366];
}
