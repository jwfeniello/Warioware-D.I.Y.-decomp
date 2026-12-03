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
struct Track {
  u8 data[0x114];
};
extern "C" {
void target_021dee6c(u8 *, u8 *), target_021def24(u8 *);
}

extern "C" void ov018_021e7094_usa_PreviewTrackInstrument(u8 *s) {
  target_021ea214(s);
  target_021dee6c(s + 0x234b4, s + 0x359c);
  if (target_021a2c48 == 4)
    target_021def24(s + 0x234b4);
  target_02039814(
      s, target_0200c3cc(target_021a2760, 0x130042 + (target_021a2c48 == 4)));
  target_021e6f48(s, 0);
  long temp = (long)target_021a2bac;
  int selected = *(int *)(s + 0x2b76c);
  u8 *p = ((Track *)(target_021a2c50 + 7))[((int)temp)].data;
  if (selected == *(volatile u8 *)((p + target_021a2c48) + 266))
    return;
  temp = (long)(p + 266)[target_021a2c48];
  (p + 266)[target_021a2c48] = selected;
  target_021e973c(s);
  (target_021a2c50 + target_021a2bac * 0x114 + target_021a2c48)[273] = (u8)temp;
  target_021e9834(s);
}
