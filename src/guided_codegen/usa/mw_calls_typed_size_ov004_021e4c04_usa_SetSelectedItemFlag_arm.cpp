/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSelectedItemFlag ov004_021e4c04_usa_SetSelectedItemFlag
/* NAMES END */
typedef unsigned char u8;
struct Flag {
  u8 active : 1;
  u8 rest : 7;
};

extern "C" void SetSelectedItemFlag(u8 *s, int index) {
  int val = *(int *)(s + 0x2b74 + index * 4);
  Flag *f = (Flag *)(s + 0x11bfc);
  if (val == 1) {
    s[0x11bfc] = (s[0x11bfc] & ~1) | 1;
  } else {
    s[0x11bfc] &= ~1;
  }
}
