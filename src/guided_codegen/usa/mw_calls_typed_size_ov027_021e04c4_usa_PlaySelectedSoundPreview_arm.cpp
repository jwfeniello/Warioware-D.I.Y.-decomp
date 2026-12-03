typedef unsigned char u8;
extern "C" {
extern int target_021e1464[][4];
void target_02037bd4(u8 *, u8 *, int, int, int),
    target_02011960(u8 *, int, int), target_02005ba4(u8 *, int),
    target_0208c368(u8 *, int), target_0208c3f0(u8 *, int),
    target_0208c3b0(u8 *, int, int);
int target_020346b8(int, int), target_02034698(int, int);
}

extern "C" void ov027_021e04c4_usa_PlaySelectedSoundPreview(u8 *s, u8 *widget) {
  target_02037bd4(s, widget, 0, 1, 0);
  target_02011960(s + 0x8d18 + (widget[188] + 4) * 0x170, 0,
                  *(int *)(s + 0xd1d4) * 8 + 1);
  target_02005ba4(s + 0xd154,
                  target_021e1464[*(int *)(s + 0xd1d4)][widget[188]]);
  target_0208c368(s + 0xd154, 127);
  int value = target_020346b8(120, *(int *)(s + 0xd1d0));
  target_0208c3f0(s + 0xd154, target_02034698(120, *(int *)(s + 0xd1d0)));
  target_0208c3b0(s + 0xd154, 65535, value);
}
