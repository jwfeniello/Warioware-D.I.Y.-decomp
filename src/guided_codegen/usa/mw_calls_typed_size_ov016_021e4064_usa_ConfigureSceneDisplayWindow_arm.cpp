typedef unsigned char u8;
extern "C" {
extern int target_020c94f4[];
void target_02042ad8(u8 *, int, int, int, int);
}

extern "C" void ov016_021e4064_usa_ConfigureSceneDisplayWindow(u8 *scene,
                                                               int mode) {
  int *window = target_020c94f4;
  switch (mode) {
  case 0:
  case 1:
  case 2:
  case 3:
    window[143] = 1;
    window[135] = 31;
    window[141] = 15;
    window[127] = 80;
    window[129] = 176;
    window[128] = 56;
    window[130] = 128;
    break;
  case 4:
    window[143] = 1;
    window[135] = 31;
    window[141] = 11;
    window[127] = 32;
    window[129] = 224;
    window[128] = 24;
    window[130] = 168;
    target_02042ad8(scene + 0x94d8, 32, 224, 24, 168);
    break;
  default:
    window[143] = 0;
    break;
  }
}
