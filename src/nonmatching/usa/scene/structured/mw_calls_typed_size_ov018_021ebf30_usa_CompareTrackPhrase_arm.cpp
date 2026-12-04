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

extern "C" int ov018_021ebf30_usa_CompareTrackPhrase(u8 *s, int track,
                                                     int first) {
  if (track != 4) {
    int bank = target_021a2bac * 276;
    int lo = first ? 0 : 16, hi = first ? 16 : 32;
    for (int i = lo; i < hi; ++i) {
      int a = ((signed char *)s + 0x2b781 + bank + track * 32)[i];
      if (a != -1 &&
          a != ((signed char *)target_021a2c50 + 7 + bank + track * 32)[i])
        return 0;
    }
  }
  return 1;
}