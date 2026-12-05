typedef unsigned char u8;
struct TransferRecord { u8 pad[10]; u8 data[166]; };
extern "C" {
extern u8 *target_021a2b90;
int target_021efae8(u8 *, u8 *);
}

extern "C" int ov005_021efbbc_usa_HasMatchingTransferRecord(u8 *s) {
  for (int i = 0; i < *(int *)(target_021a2b90 + 0x1738); ++i) {
    if (*(int *)(target_021a2b90 + i * 4 + 0x1a58) &&
        target_021efae8(s, ((TransferRecord *)(target_021a2b90 + 0x1a64))[i].data))
      return 1;
  }
  return 0;
}
