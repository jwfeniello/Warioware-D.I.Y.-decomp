typedef unsigned char u8;
extern "C" {
extern u8 *target_021a2b90;
int target_021efae8(u8 *, u8 *);
}

extern "C" int ov005_021efbbc_usa_HasMatchingTransferRecord(u8 *s) {
  for (int i = 0; i < *(int *)(target_021a2b90 + 0x1738); ++i) {
    if (*(int *)(target_021a2b90 + i * 4 + 0x1a58) &&
        target_021efae8(s, (target_021a2b90 + 0x1a64 + i * 176) + 10))
      return 1;
  }
  return 0;
}