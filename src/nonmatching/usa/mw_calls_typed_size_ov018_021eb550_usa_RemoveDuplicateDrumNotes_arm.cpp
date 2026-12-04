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
struct Pattern {
  signed char pad[7];
  signed char tracks[4][32];
  signed char drums[4][32];
  signed char tail[13];
};

extern "C" void ov018_021eb550_usa_RemoveDuplicateDrumNotes(u8 *s, int step) {
  {
    int row = 3;
    for (;;) {
      if (!(row >= 1))
        break;
      for (int other = row - 1; other >= 0; --other) {
        if ((step +
             ((signed char *)target_021a2c50 + 7 + target_021a2bac * 276) +
             (row) * 32)[128] != -1 &&
            (step +
             ((signed char *)target_021a2c50 + 7 + target_021a2bac * 276) +
             (row) * 32)[128] ==
                (step +
                 ((signed char *)target_021a2c50 + 7 + target_021a2bac * 276) +
                 (other) * 32)[128]) {
          (step + ((signed char *)target_021a2c50 + 7 + target_021a2bac * 276) +
           (row) * 32)[128] = -1;
          break;
        }
      }
      --row;
    }
  }
  for (int row = 0; row < 3; ++row) {
    if ((step + ((signed char *)target_021a2c50 + 7 + target_021a2bac * 276) +
         (row) * 32)[128] == -1) {
      for (int i = row; i < 3; ++i) {
        (step + ((signed char *)target_021a2c50 + 7 + target_021a2bac * 276) +
         (i) * 32)[128] =
            (step +
             ((signed char *)target_021a2c50 + 7 + target_021a2bac * 276) +
             (i + 1) * 32)[128];
      }
      (step + ((signed char *)target_021a2c50 + 7 + target_021a2bac * 276) +
       (3) * 32)[128] = -1;
    }
  }
}