typedef unsigned char u8;
extern "C" {
extern u8 target_021a4d24[], target_021a5d24[], target_021a2d24[],
    target_021cad24[];
extern int target_021a2c04, target_021a2c24;
void target_0202c1a4(u8 *, u8 *), target_0202c25c(u8 *),
    target_02002298(void *, int);
}
extern "C" {
extern int target_021a2c6c, target_021a2c70;
void target_021ec758(u8 *);
int target_0202a630(u8 *, int, int), target_0202a66c(u8 *, int, int);
}

extern "C" void ov002_021e4bc8_usa_StartMenuSelectionDetail(u8 *scene) {
  u8 *data = target_021a2d24 + 12288;
  target_0202c1a4(target_021a2d24, data);
  *(u8 **)(target_021cad24 + 0xb2c) = data;
  if (target_021cad24[0xb08])
    target_0202c25c(target_021a2d24);
  switch (target_021a2c04) {
  case 0:
  default:
    target_02002298(*(void **)(scene + 16), 19);
    {
      target_021ec758(scene);
      int selected;
      int index = *(int *)(scene + 0x2dc48);
      switch (*(int *)(target_021cad24 + 0xb10)) {
      case 0:
        selected = target_0202a630(target_021a2d24, 0, index);
        break;
      case 1:
      default:
        selected = target_0202a66c(target_021a2d24, 0, index);
        break;
      }
      target_021a2c6c = selected;
      target_021a2c70 = 3;
    }
    break;
  case 1:
    target_02002298(*(void **)(scene + 16), 25);
    break;
  case 2:
    target_02002298(*(void **)(scene + 16), 27);
    break;
  }
  target_021a2c24 = 1;
}
