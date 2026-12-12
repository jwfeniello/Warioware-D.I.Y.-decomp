/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfigureSceneDisplayWindow ov016_021e4064_usa_ConfigureSceneDisplayWindow
#define gScreens target_020c94f4
#define SetWindowRect target_02042ad8
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern int gScreens[];
void SetWindowRect(u8 *, int, int, int, int);
}

extern "C" void ConfigureSceneDisplayWindow(u8 *scene,
                                                               int mode) {
  int *window = gScreens;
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
    SetWindowRect(scene + 0x94d8, 32, 224, 24, 168);
    break;
  default:
    window[143] = 0;
    break;
  }
}
