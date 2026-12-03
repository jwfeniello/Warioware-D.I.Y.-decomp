typedef unsigned char u8;
extern "C" {
extern u8 target_021a2760[];
void target_020123a0(u8 *, int, int, int, int, int, int, int, int, u8 *, int,
                     u8 *, int, int, int),
    target_0200ea20(u8 *, int);
u8 *target_0200c3cc(u8 *, int);
}

extern "C" void ov000_021e126c_usa_ShowTimedIntroCaption(u8 *s, int number,
                                                         int time) {
  int elapsed = *(int *)(s + 0x9808) >> 12;
  int shown = *(int *)(s + 0x9810);
  if ((shown < number) && (elapsed > time)) {
    target_020123a0(s + 38468, *(int *)(s + 0x24d0), 0, 43, 6, 0, 16, 16, 16,
                    target_0200c3cc(target_021a2760, number + 0x3bffff), 0,
                    s + 0x2be0, 12, 2, 2);
    target_0200ea20(s + 38468, 1);
    *(int *)(s + 0x9810) = number;
    if (number == 3) {
      target_020123a0(s + 38688, *(int *)(s + 0x24d0), 0, 50, 6, 0, 16, 16, 16,
                      target_0200c3cc(target_021a2760, 0x3c0001), 0, s + 0x2be0,
                      12, 2, 2);
      target_0200ea20(s + 38688, 1);
    }
  }
}
