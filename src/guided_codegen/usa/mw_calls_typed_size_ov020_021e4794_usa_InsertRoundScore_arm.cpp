/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InsertRoundScore ov020_021e4794_usa_InsertRoundScore
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern unsigned short *target_021a2c6c;
extern int target_021a2c70;
struct SaveFlags {
  u8 pad[0xb08];
  u8 dirty;
};
extern SaveFlags target_021cad24;
}
extern "C" void InsertRoundScore(u8 *self) {
  if (!target_021a2c6c)
    return;
  for (int i = 0; i < target_021a2c70; ++i) {
    if (((*(int *)(self + 0x411f8)) > 999 ? 999 : (*(int *)(self + 0x411f8))) >
        target_021a2c6c[i]) {
      self[0x41208] = 1;
      for (int j = target_021a2c70 - 1; j > i; --j)
        target_021a2c6c[j] = target_021a2c6c[j - 1];
      target_021a2c6c[i] =
          ((*(int *)(self + 0x411f8)) > 999 ? 999 : (*(int *)(self + 0x411f8)));
      target_021cad24.dirty = 1;
      return;
    }
  }
}
