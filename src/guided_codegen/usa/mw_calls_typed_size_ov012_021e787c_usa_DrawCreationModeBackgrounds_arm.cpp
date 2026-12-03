typedef unsigned char u8;
extern "C" {
extern u8 target_021a0ad0[], target_021a0ae4[], target_021a0af8[],
    target_021a0b0c[], target_021a0b20[], target_021a0b48[], target_021a0b5c[],
    target_021ef1d0[], target_021ef35c[], target_021ef21c[], target_021ef22c[],
    target_021cad24[];
extern int target_021a2ca8, target_021a2ca4, target_021a2bd4;
int target_02030914(u8 *), target_020309f4(u8 *, int);
void target_02008e20(u8 *, int), target_02008fac(u8 *, int, u8 *),
    target_0200136c(u8 *), target_020169b0(u8 *, int, int, int, int, int, int),
    target_0200910c(u8 *, int, int, int, int, u8 *),
    target_02009380(u8 *, u8 *, int, int), target_02008c18(u8 *),
    target_02008fe0(u8 *, int, int, u8 *), target_02008c44(u8 *);
}

extern "C" void ov012_021e787c_usa_DrawCreationModeBackgrounds(u8 *scene) {
  target_02008e20(target_021a0af8, 0);
  target_02008e20(target_021a0b0c, 0);
  u8 *layer = target_021a0ad0 + 80;
  target_02008e20(target_021a0ae4, 0);
  target_02008e20(layer, 0);
  target_02008e20(target_021a0b48, 0);
  target_02008e20(target_021a0b5c, 0);
  target_02008fac(target_021a0ad0, 0,
                  scene + 0x2780 + *(short *)(scene + 0x296a) * 20);
  target_0200136c(target_021ef1d0);
  switch (*(short *)(scene + 0x296a)) {
  case 0:
    if (!target_021a2ca8 &&
        target_02030914(*(u8 **)(target_021cad24 + 0xb2c))) {
      target_020169b0(scene + 0x1e82c, 4, 4, 0, 1, 0, 0);
      target_0200910c(layer, 3, 3, 26, 18, scene + 0x2730);
    }
    break;
  case 1:
    if (!target_020309f4(*(u8 **)(target_021cad24 + 0xb2c), 0))
      target_02008e20(layer, 0);
    else
      target_02009380(layer, target_021ef35c, 0, 0);
    break;
  case 2:
    target_020169b0(scene + 0x1e82c, 4, 4, target_021a2ca4 != 0, 1, 0, 0);
    target_0200910c(layer, 3, 3, 26, 18, scene + 0x2730);
    break;
  case 3:
    if (target_021a2bd4 == 1) {
      target_02009380(layer, target_021ef21c, 0, 0);
      u8 map[20];
      target_02008c18(map);
      target_02009380(map, target_021ef22c, 0, 0);
      target_02008fe0(target_021a0b48, 4, 4, map);
      target_02008c44(map);
    }
    break;
  }
}
