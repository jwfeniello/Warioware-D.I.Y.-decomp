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
struct W {
  u8 bytes[368];
};
extern "C" {
void target_0200aa2c(u8 *, short), target_0200ea20(u8 *, int);
}
extern "C" const short target_02208398[];
struct Score {
  u8 data[276];
};
struct Notes {
  u8 notes[256], vol[5], tail[15];
};

extern "C" void ov018_021eb2a8_usa_RefreshTrackVolumeSprite(u8 *s) {
  target_0200ea20(s + 0x205a4, ((target_021a2bac * 276 + target_021a2c50) +
                                target_021a2c48)[263] != 0);
  target_0200aa2c(s + 0x204fc, target_02208398[4] +
                                   ((target_021a2bac * 276 + target_021a2c50) +
                                    target_021a2c48)[263]);
  int track = *(volatile int *)&target_021a2c48;
  Notes *notes = (Notes *)(target_021a2c50 + 7);
  int bar = target_021a2bac;
  long row = (long)(notes[bar].vol);
  row += track;
  int v = *(u8 *)row;
  if (v)
    target_0200aa2c(s + 0x2066c, target_02208398[36] + v - 1);
}
