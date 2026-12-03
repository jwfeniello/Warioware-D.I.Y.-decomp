typedef unsigned char u8;
extern "C" {
extern u8 target_021cad24[];
void target_02011960(u8 *, int, int), target_020346e8(u8 *, int),
    target_021e1030(u8 *, int), target_021e1204(u8 *);
}

extern "C" void ov027_021df8e0_usa_SelectNextSceneItem(u8 *s, u8 *widget) {
  int index = widget[188];
  if (s[0xd168]) {
    target_02011960(s + 0x3098, 0, 2);
    s[0xd168] = 0;
  }
  *(int *)(s + 0xd160) = index;
  *(int *)(s + 0xd164) = index + 1;
  if (*(int *)(s + 0xd164) >= (*(u8 **)(target_021cad24 + 0xb2c))[0x102])
    *(int *)(s + 0xd164) = 0;
  target_020346e8(s + 0xd1a4, *(int *)(s + 0xd160) * 32);
  target_021e1030(s, *(int *)(s + 0xd160));
  target_021e1204(s);
}
