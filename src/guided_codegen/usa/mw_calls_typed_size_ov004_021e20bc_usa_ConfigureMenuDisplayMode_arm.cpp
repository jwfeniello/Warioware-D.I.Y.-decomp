/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfigureMenuDisplayMode ov004_021e20bc_usa_ConfigureMenuDisplayMode
#define gScreens target_020c94f4
#define ResetScreenSettings target_02003b50
#define ApplyDisplaySettings target_02003e9c
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern int gScreens[];
void ResetScreenSettings(int *), ApplyDisplaySettings(int *);
}

extern "C" void ConfigureMenuDisplayMode(u8 *s, int mode) {
  int *display = gScreens;
  ResetScreenSettings(gScreens);
  switch (mode) {
  default:
    break;
  case 0: {
    display[101] = 0;
    display[78] = 0x15;
    display[101] = 0;
    display[100] = 1;
    display[102] = 2;
    display[99] = 3;
    display[79] = 0;
    display[83] = 0;
    display[87] = 0;
    display[93] = 0;
    display[82] = 1;
    display[86] = 3;
    display[92] = 5;
    display[98] = 7;
    display[1] = 1;
    display[4] = 0x18;
    display[27] = 1;
    display[26] = 0;
    display[25] = 2;
    display[28] = 3;
    display[5] = 0;
    display[9] = 0;
    display[13] = 0;
    display[20] = 1;
    display[8] = 1;
    display[12] = 3;
    display[18] = 5;
    display[24] = 7;
    break;
  }
  case 2: {
    display[101] = 0;
    display[78] = 0x15;
    display[101] = 0;
    display[100] = 1;
    display[102] = 2;
    display[99] = 3;
    display[79] = 0;
    display[83] = 0;
    display[87] = 0;
    display[93] = 0;
    display[82] = 1;
    display[86] = 3;
    display[92] = 5;
    display[98] = 7;
    display[1] = 0;
    display[4] = 0x13;
    display[27] = 1;
    display[26] = 0;
    display[28] = 2;
    display[25] = 3;
    display[5] = 0;
    display[9] = 0;
    display[13] = 0;
    display[19] = 0;
    display[8] = 1;
    display[12] = 3;
    display[18] = 5;
    display[24] = 7;
    break;
  }
  case 3: {
    display[101] = 0;
    display[78] = 0x17;
    display[101] = 0;
    display[100] = 1;
    display[102] = 2;
    display[99] = 3;
    display[79] = 0;
    display[83] = 0;
    display[87] = 0;
    display[93] = 0;
    display[82] = 1;
    display[86] = 3;
    display[92] = 5;
    display[98] = 7;
    display[143] = 1;
    display[135] = 0x1F;
    display[141] = 0x1D;
    display[1] = 0;
    display[4] = 0x13;
    display[27] = 1;
    display[26] = 0;
    display[28] = 2;
    display[25] = 3;
    display[5] = 0;
    display[9] = 0;
    display[13] = 0;
    display[19] = 0;
    display[8] = 1;
    display[12] = 3;
    display[18] = 5;
    display[24] = 7;
    break;
  }
  case 1:
  case 4: {
    display[101] = 0;
    display[78] = 0x17;
    display[101] = 0;
    display[100] = 1;
    display[102] = 2;
    display[99] = 3;
    display[79] = 0;
    display[83] = 0;
    display[87] = 0;
    display[93] = 0;
    display[82] = 1;
    display[86] = 3;
    display[92] = 5;
    display[98] = 7;
    display[143] = 1;
    display[135] = 0x1F;
    display[141] = 0x1D;
    display[1] = 0;
    display[4] = 0x17;
    display[27] = 1;
    display[26] = 0;
    display[28] = 2;
    display[25] = 3;
    display[5] = 0;
    display[9] = 0;
    display[13] = 0;
    display[19] = 0;
    display[8] = 1;
    display[12] = 3;
    display[18] = 5;
    display[24] = 7;
    break;
  }
  case 5: {
    display[101] = 0;
    display[78] = 0x17;
    display[101] = 0;
    display[100] = 1;
    display[102] = 2;
    display[99] = 3;
    display[79] = 0;
    display[83] = 0;
    display[87] = 0;
    display[93] = 0;
    display[82] = 1;
    display[86] = 3;
    display[92] = 5;
    display[98] = 7;
    display[1] = 0;
    display[4] = 0x11;
    display[27] = 1;
    display[26] = 0;
    display[28] = 2;
    display[25] = 3;
    display[5] = 0;
    display[9] = 0;
    display[13] = 0;
    display[19] = 0;
    display[8] = 1;
    display[12] = 3;
    display[18] = 5;
    display[24] = 7;
    break;
  }
  case 6: {
    display[101] = 0;
    display[78] = 0x17;
    display[101] = 0;
    display[100] = 1;
    display[102] = 2;
    display[99] = 3;
    display[79] = 0;
    display[83] = 0;
    display[87] = 0;
    display[93] = 0;
    display[82] = 1;
    display[86] = 3;
    display[92] = 5;
    display[98] = 7;
    display[1] = 0;
    display[4] = 0x1D;
    display[26] = 0;
    display[27] = 1;
    display[28] = 2;
    display[25] = 3;
    display[5] = 0;
    display[9] = 0;
    display[13] = 1;
    display[19] = 1;
    display[8] = 1;
    display[12] = 3;
    display[18] = 5;
    display[24] = 7;
    break;
  }
  case 7: {
    display[101] = 0;
    display[78] = 0x11;
    display[101] = 0;
    display[100] = 1;
    display[102] = 2;
    display[99] = 3;
    display[79] = 0;
    display[83] = 0;
    display[87] = 0;
    display[93] = 0;
    display[82] = 1;
    display[86] = 3;
    display[92] = 5;
    display[98] = 7;
    display[1] = 0;
    display[4] = 0x11;
    display[26] = 0;
    display[27] = 1;
    display[28] = 2;
    display[25] = 3;
    display[5] = 0;
    display[9] = 0;
    display[13] = 0;
    display[19] = 0;
    display[8] = 1;
    display[12] = 3;
    display[18] = 5;
    display[24] = 7;
    break;
  }
  case 8: {
    display[101] = 0;
    display[78] = 0x13;
    display[101] = 0;
    display[100] = 1;
    display[102] = 2;
    display[99] = 3;
    display[79] = 0;
    display[83] = 0;
    display[87] = 0;
    display[93] = 0;
    display[82] = 1;
    display[86] = 3;
    display[92] = 5;
    display[98] = 7;
    display[1] = 0;
    display[4] = 0x17;
    display[26] = 0;
    display[27] = 1;
    display[28] = 2;
    display[25] = 3;
    display[5] = 0;
    display[9] = 0;
    display[13] = 0;
    display[19] = 0;
    display[8] = 1;
    display[12] = 3;
    display[18] = 5;
    display[24] = 7;
    break;
  }
  case 9: {
    display[101] = 0;
    display[78] = 0x13;
    display[101] = 0;
    display[100] = 1;
    display[102] = 2;
    display[99] = 3;
    display[79] = 0;
    display[83] = 0;
    display[87] = 0;
    display[93] = 0;
    display[82] = 1;
    display[86] = 3;
    display[92] = 5;
    display[98] = 7;
    display[1] = 0;
    display[4] = 0x15;
    display[26] = 0;
    display[27] = 1;
    display[28] = 2;
    display[25] = 3;
    display[5] = 1;
    display[9] = 0;
    display[13] = 1;
    display[19] = 0;
    display[8] = 1;
    display[12] = 3;
    display[18] = 5;
    display[24] = 7;
    break;
  }
  }
  ApplyDisplaySettings(display);
}
