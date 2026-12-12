/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetTransferBankColumn0CF0 ov005_021f0cf0_usa_GetTransferBankColumn0CF0
/* NAMES END */
typedef unsigned char u8;
extern "C" u8 *target_021a2b90;
struct Layout {
  u8 reserved[256];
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

extern "C" u8 *GetTransferBankColumn0CF0(void *, int bank,
                                                            int i) {
  Layout *z = 0;
  Store *s = (Store *)target_021a2b90;
  int w = (int)z->column;
  int off = w * s->counts[bank];
  w = i * 4;
  int nv = w;
  off += nv;
  return s->banks[bank].data + off;
}