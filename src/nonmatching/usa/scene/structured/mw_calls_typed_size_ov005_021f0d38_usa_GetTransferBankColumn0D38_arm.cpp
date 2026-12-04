typedef unsigned char u8;
extern "C" u8 *target_021a2b90;
struct Layout {
  u8 reserved[260];
  u8 column[1];
};
struct Bank {
  u8 data[0x30f0];
};
struct Store {
  u8 pad[0x1a58];
  int counts[4];
  u8 rest[0xf8e8 - 0x1a68];
  Bank banks[1];
};

extern "C" u8 *ov005_021f0d38_usa_GetTransferBankColumn0D38(void *, int bank,
                                                            int i) {
  u8 *s = target_021a2b90;
  u8 *p = 0;
  p = ((Layout *)p)->column;
  int off = (unsigned)p * (*(int *)(s + bank * 4 + 0x1a58)) + i * 1;
  u8 *base = s + bank * 0x30f0 + 0xf8e8;
  return (base) + (off);
}