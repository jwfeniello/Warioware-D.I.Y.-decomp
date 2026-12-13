/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetTransferRecordInPair ov005_021ed528_usa_GetTransferRecordInPair
/* NAMES END */
typedef unsigned char u8;
struct Pair {
  u8 record[2][28];
};
extern "C" {
extern int target_021a2bd8;
extern u8 *target_021a2b90;
}

extern "C" u8 *GetTransferRecordInPair(void *, int group,
                                                          int index) {
  switch (target_021a2bd8) {
  case 0:
    return ((Pair *)(target_021a2b90 + 0x818))[group].record[index];
  default:
    return ((Pair *)(target_021a2b90 + 0x770))[group].record[index];
  }
}
