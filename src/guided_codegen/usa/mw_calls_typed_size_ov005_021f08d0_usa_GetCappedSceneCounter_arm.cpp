/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetCappedSceneCounter ov005_021f08d0_usa_GetCappedSceneCounter
#define ParseTransferRecordNumber target_021dea28
/* NAMES END */
typedef unsigned char u8;
struct Counter {
  u8 reserved[2];
  u8 value[2];
};
extern "C" {
extern u8 *target_021a2b90;
unsigned ParseTransferRecordNumber(u8 *);
}

extern "C" unsigned GetCappedSceneCounter() {
  u8 *state = target_021a2b90;
  if (*(int *)(state + 0x1bc4) <= 0)
    return 0;
  unsigned count = ParseTransferRecordNumber((u8 *)((int)(state + 0x1bc8) + 2));
  return count < 100 ? count : 99;
}
