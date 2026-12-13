/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitializeTransferStateFields ov005_021dee44_usa_InitializeTransferStateFields
/* NAMES END */
typedef unsigned char u8;

extern "C" void InitializeTransferStateFields(u8 *s) {
  *(int *)(s + 0x0) = 0;
  *(int *)(s + 0x4) = 0;
  *(int *)(s + 0x8) = 0;
  *(int *)(s + 0xc) = 0;
  *(int *)(s + 0x10) = 0;
  *(int *)(s + 0x14) = 0;
  *(int *)(s + 0x18) = 0;
  *(int *)(s + 0x1c) = 0;
  *(int *)(s + 0x20) = 0;
  *(int *)(s + 0x24) = 0;
  *(int *)(s + 0x28) = 0;
  *(int *)(s + 0x2c) = 0;
  *(int *)(s + 0x30) = 0;
  *(int *)(s + 0x34) = 0;
  *(int *)(s + 0x38) = 0;
  *(int *)(s + 0xa0) = 0;
  *(int *)(s + 0xa4) = 0;
  *(int *)(s + 0xcc) = 0;
  *(int *)(s + 0xd0) = 0;
  *(int *)(s + 0xd4) = 0;
  *(int *)(s + 0xd8) = 0;
  s[0xdc] = 1;
  s[0xdd] = 0;
  s[0xde] = 0;
  *(int *)(s + 0xe0) = 0;
  *(int *)(s + 0x664) = 0;
  s[0x668] = 0;
  *(int *)(s + 0x71c) = 0;
  s[0x720] = 0;
  *(int *)(s + 0x7d4) = 0;
  *(int *)(s + 0xc60) = 0;
  s[0xe2c] = 0;
  s[0xe2e] = 0;
  s[0xe2f] = 0;
  *(int *)(s + 0xe40) = 0;
  for (int i = 0; i < 2; i++) {
    *(int *)(s + 0xaf4 + i * 4) = 0;
    s[0xafc + i] = 0;
  }
}
