typedef unsigned char u8;
extern "C" {
extern u8 target_021cad24[];
extern u8 *target_021cb850;
int target_02030914(u8 *), target_02030964(u8 *, int),
    target_021e9e64(u8 *, int), target_02030a34(u8 *, int, int);
void target_02011960(u8 *, int, int), target_0200ea20(u8 *, int);
}

extern "C" void ov012_021e8460_usa_RefreshObjectSlotButtons(u8 *scene) {
  int i;
  u8 **owner = (u8 **)(target_021cad24 + 0xb2c);
  target_02011960(scene + 0x9a54, !target_02030914(*owner), 0);
  for (i = 0; i < 15; i++) {
    if (target_02030964(*owner, i)) {
      u8 *widget = scene + 0x9a54 + (i + 1) * 368;
      target_02011960(widget, 0, 0);
      widget[32] &= ~128;
    } else if (!target_021e9e64(scene, i)) {
      u8 *widget = scene + 0x9a54 + (i + 1) * 368;
      target_02011960(widget, 1, 0);
      widget[32] &= ~128;
    } else {
      u8 *widget = scene + 0x9a54 + (i + 1) * 368;
      target_02011960(widget, 2, 0);
      widget[32] |= 128;
    }
    target_0200ea20(scene + 0x9a54 + (i + 18) * 368,
                    target_02030a34(*owner, i, 0));
  }
}
