/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HasTransferRecordName_021efb34 ov005_021efb34_usa_HasTransferRecordName
#define ParseDateAndCheckTransferRecord target_021efae8
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 *target_021a2b90;
int ParseDateAndCheckTransferRecord(void *, u8 *);
}
struct Rec {
  u8 pre[10];
  u8 name[1];
};

extern "C" int HasTransferRecordName_021efb34(void *s) {
  u8 *d = target_021a2b90;
  if (*(int *)(d + 0x15c8) && ParseDateAndCheckTransferRecord(s, ((Rec *)(d + 0x15d0))->name))
    return 1;
  return 0;
}
