/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetUpCompanyRoomDisplay ov004_021e20bc_usa_ConfigureMenuDisplayMode
#define gScreens target_020c94f4
#define ResetScreenSettings target_02003b50
#define ApplyDisplaySettings target_02003e9c
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/company.h"
extern "C" {
void ResetScreenSettings(int *), ApplyDisplaySettings(int *);
}

/* gScreens as words: [i] a word of the main screen's settings, [i + 74]
 * (SUB_WORD) the same word of the sub screen's (sizeof(ScreenSettings) is
 * 0x128 bytes). Word 4 is ScreenSettings.layers; the meaning of the other
 * words is not known yet (they look like BG priorities 0-3 and BG modes). */
#define SCREEN_WORDS (sizeof(ScreenSettings) / 4)
#define LAYERS_WORD 4

/* Sets up both screens for `room` (enum CompanyRoom): resets the screen
 * settings, writes the room's words (the visible layers in word 4: the
 * sub screen 0x15, 0x17, 0x11 or 0x13, the main screen 0x11-0x1D), and
 * applies them. */
extern "C" void SetUpCompanyRoomDisplay(CompanyScene *s, int room) {
  int *display = (int *)gScreens;
  ResetScreenSettings((int *)gScreens);
  switch (room) {
  default:
    break;
  case COMPANY_ROOM_LOBBY: {
    display[101] = 0;
    display[SCREEN_WORDS + LAYERS_WORD] = 0x15;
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
    display[LAYERS_WORD] = 0x18;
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
  case COMPANY_ROOM_CLASS: {
    display[101] = 0;
    display[SCREEN_WORDS + LAYERS_WORD] = 0x15;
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
    display[LAYERS_WORD] = 0x13;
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
  case COMPANY_ROOM_LESSONS: {
    display[101] = 0;
    display[SCREEN_WORDS + LAYERS_WORD] = 0x17;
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
    display[LAYERS_WORD] = 0x13;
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
  case COMPANY_ROOM_JOBS:
  case COMPANY_ROOM_STEPS: {
    display[101] = 0;
    display[SCREEN_WORDS + LAYERS_WORD] = 0x17;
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
    display[LAYERS_WORD] = 0x17;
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
  case COMPANY_ROOM_DOJO: {
    display[101] = 0;
    display[SCREEN_WORDS + LAYERS_WORD] = 0x17;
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
    display[LAYERS_WORD] = 0x11;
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
  case COMPANY_ROOM_PROBLEM: {
    display[101] = 0;
    display[SCREEN_WORDS + LAYERS_WORD] = 0x17;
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
    display[LAYERS_WORD] = 0x1D;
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
  case COMPANY_ROOM_HINT: {
    display[101] = 0;
    display[SCREEN_WORDS + LAYERS_WORD] = 0x11;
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
    display[LAYERS_WORD] = 0x11;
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
  case COMPANY_ROOM_RESULT: {
    display[101] = 0;
    display[SCREEN_WORDS + LAYERS_WORD] = 0x13;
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
    display[LAYERS_WORD] = 0x17;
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
  case COMPANY_ROOM_9: {
    display[101] = 0;
    display[SCREEN_WORDS + LAYERS_WORD] = 0x13;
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
    display[LAYERS_WORD] = 0x15;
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
