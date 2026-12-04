typedef unsigned char u8;
extern "C" {
extern u8 *target_021a2c50;
extern int target_021a2bac, target_021a2c48;
extern u8 target_021a2760[];
void target_021ea214(u8 *), target_021eae58(u8 *, int),
    target_021eaeac(u8 *, int), target_02039814(u8 *, int),
    target_021e6f48(u8 *, int), target_021e973c(u8 *), target_021e9834(u8 *);
int target_0200c3cc(u8 *, int);
}
struct Bar {
  u8 data[0x114];
};
extern "C" void target_020956d8(void *, void *, unsigned);

extern "C" void ov018_021e99a8_usa_ClearMovedNotes(u8 *s) {
  if (*(int *)(s + 0x2b744) != 2)
    return;
  if (target_021a2c48 != 4) {
    target_020956d8(s + 0x2bce5 + target_021a2c48 * 32,
                    ((signed char *)target_021a2c50 + target_021a2bac * 276) +
                        7 + target_021a2c48 * 32,
                    32);
    int dx = *(int *)(s + 0x2bf10), page = *(int *)(s + 0x2b74c);
    int high = page + (*(int *)(s + 0x2bf08) + dx) / 12;
    {
      int i = page + (*(int *)(s + 0x2bf00) + dx) / 12;
      if (i < high) {
        do {
          if (i >= 0 && i < 32)
            (((signed char *)target_021a2c50 + target_021a2bac * 276) +
             target_021a2c48 * 32 + i)[7] = -1;
          ++i;
        } while (i < high);
      }
    }
  } else {
    target_020956d8(s + 0x2bd65,
                    ((signed char *)target_021a2c50 + target_021a2bac * 276) +
                        7 + 128,
                    128);
    int dx = *(int *)(s + 0x2bf10), page = *(int *)(s + 0x2b74c);
    int high = page + (*(int *)(s + 0x2bf08) + dx) / 12;
    for (int i = page + (*(int *)(s + 0x2bf00) + dx) / 12; i < high; ++i) {
      if (i >= 0 && i < 32)
        for (int j = 0; j < 4; ++j)
          (i + ((signed char *)target_021a2c50 + target_021a2bac * 276) +
           j * 32)[135] = -1;
    }
  }
}