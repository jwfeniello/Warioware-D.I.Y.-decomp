typedef unsigned char u8;
extern "C" {
extern u8 target_021a4d24[], target_021a5d24[], target_021a2d24[],
    target_021cad24[];
extern int target_021a2c04, target_021a2c24;
void target_0202c1a4(u8 *, u8 *), target_0202c25c(u8 *),
    target_02002298(void *, int);
}

extern "C" void ov002_021e4b24_usa_StartSelectedMenuSequence(u8 *scene) {
  u8 *data = target_021a2d24 + 12288;
  target_0202c1a4(target_021a2d24, data);
  *(u8 **)(target_021cad24 + 0xb2c) = data;
  if (target_021cad24[0xb08])
    target_0202c25c(target_021a2d24);
  switch (target_021a2c04) {
  case 0:
  default:
    target_02002298(*(void **)(scene + 16), 10);
    break;
  case 1:
    target_02002298(*(void **)(scene + 16), 16);
    break;
  case 2:
    target_02002298(*(void **)(scene + 16), 18);
    break;
  }
  target_021a2c24 = 1;
}
