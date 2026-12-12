/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitializeRecordPairs main_0200afa8_usa_InitializeRecordPairs
#define ResetRecordPairTable target_020891a4
#define NNS_G2dResetOamManagerBuffer target_02088ff4
/* NAMES END */
typedef unsigned char u8;
struct Pairs {
  u8 controllers[2][28];
  u8 entries[2][48];
};
extern void ResetRecordPairTable(void *), NNS_G2dResetOamManagerBuffer(void *);
void InitializeRecordPairs(struct Pairs *pairs) {
  int i = 0;
  while (i < 2) {
    ResetRecordPairTable(pairs->entries[i]);
    NNS_G2dResetOamManagerBuffer(pairs->controllers[i]);
    ((int *)((u8 *)pairs + 0x1b98))[i] = 0;
    i++;
  }
}
