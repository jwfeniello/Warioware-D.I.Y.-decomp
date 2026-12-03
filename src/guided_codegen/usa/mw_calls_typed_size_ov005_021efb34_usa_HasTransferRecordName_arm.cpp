typedef unsigned char u8;
extern "C" {
extern u8 *target_021a2b90;
int target_021efae8(void *, u8 *);
}
struct Rec {
  u8 pre[10];
  u8 name[1];
};

extern "C" int ov005_021efb34_usa_HasTransferRecordName(void *s) {
  u8 *d = target_021a2b90;
  if (*(int *)(d + 0x15c8) && target_021efae8(s, ((Rec *)(d + 0x15d0))->name))
    return 1;
  return 0;
}
