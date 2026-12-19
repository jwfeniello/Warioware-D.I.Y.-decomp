/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetBoardScreen ov005_021fa784_usa_Function
#define ShowBoardPaper target_021fb90c
#define FillTilemapRange target_02008e20
#define FillTilemapSequence target_02009770
#define CopyScreenToLayer target_021fa554
#define DrawBoardHeading target_021fb9c4
#define gScreens target_020c94f4
#define gBgLayers target_021a0ad0
/* NAMES END */
#include "wwdiy/center_exchange.h"
typedef unsigned char u8;
typedef unsigned short u16;
typedef int s32;

extern "C" void ShowBoardPaper(void *, int);
extern "C" void FillTilemapRange(void *, int);
extern "C" void FillTilemapSequence(void *, int x, int y, u16 firstTile, int width, int height);
extern "C" void CopyScreenToLayer(void *, int layer, u8 *screen);
extern "C" void DrawBoardHeading(void *);
extern "C" int gCenterCrateOwner;

/* The touch screen's settings, as offsets from gScreens (ScreenSettings):
 * the priorities of the layers (0 in front) and where their screens and
 * characters are. */
#define DISPLAY(o) (*(s32 *)(display + (o)))
#define DISPLAY_LAYERS 0x10
#define BG0_CHAR_BASE 0x20
#define BG0_UNKNOWN 0x24
#define BG1_CHAR_BASE 0x30
#define BG1_UNKNOWN 0x34
#define BG2_CHAR_BASE 0x48
#define BG2_UNKNOWN 0x4c
#define BG3_CHAR_BASE 0x60
#define PRIORITY_64 0x64
#define PRIORITY_68 0x68
#define PRIORITY_6C 0x6c
#define PRIORITY_70 0x70
/* A screen of the scene, as it is addressed here. */
#define SCREEN(index) (b + 0x8cc + (index) * 0x14)
#define TEXT_SCREEN (b + 0xb74)        /* buffer28B74: the tiles text is drawn into */

/* Sets the touch screen to a layout (enum CenterLayout). Each has its
 * tilemaps on up to four BGs - the desk or board behind, a paper or the
 * picture of the page, a layer of text tiles -, its order of the layers, and
 * whether the heading is drawn. Layers marked in `everyFrame` are sent to
 * VRAM each frame (uploadLayer), the others once. */
extern "C" void SetBoardScreen(u8 *scene, int layout) {
#define SCENE ((CenterScene *)scene)
  u8 *display = (u8 *)gScreens;
  u8 *layers = (u8 *)gBgLayers;
  int mask = 0, hasText = 0, storeTabs = 0, hasHeading = 0, textPalette = 0xd;
  u8 *screens[8];
  u8 enabled[8];
  u8 everyFrame[8];
  for (int i = 0; i < 8; i++) {
    screens[i] = 0;
    enabled[i] = 0;
    everyFrame[i] = 0;
  }
  DISPLAY(BG2_CHAR_BASE) = 6;
  DISPLAY(PRIORITY_68) = 0;
  DISPLAY(PRIORITY_6C) = 1;
  DISPLAY(PRIORITY_70) = 2;
  DISPLAY(PRIORITY_64) = 3;
  DISPLAY(BG1_CHAR_BASE) = 3;
  DISPLAY(0x14) = 0;
  DISPLAY(BG0_UNKNOWN) = 2;
  DISPLAY(BG1_UNKNOWN) = 2;
  DISPLAY(BG2_UNKNOWN) = 2;
  DISPLAY(BG0_CHAR_BASE) = 1;
  DISPLAY(BG3_CHAR_BASE) = 1;
  ShowBoardPaper(scene, 0);
  SCENE->boardScreenSets++;
  SCENE->layout = layout;
  everyFrame[1] = 1;
#define b (scene + 0x28000)
  switch (layout) {
  case CENTER_LAYOUT_DESK_ONLY:
    screens[0] = SCREEN(2);                   /* CENTER_SCREEN_BASE */
    mask = 3;
    break;
  case CENTER_LAYOUT_BOARD_ONLY:
    screens[0] = SCREEN(3);                   /* CENTER_SCREEN_BOARD0 */
    mask = 3;
    break;
  case CENTER_LAYOUT_MENU:
    hasHeading = 1;
    screens[0] = SCREEN(3);
    screens[3] = SCREEN(10);                  /* CENTER_SCREEN_PAPER0 */
    mask = 0xb;
    break;
  case CENTER_LAYOUT_MENU_OPENING:
    hasHeading = 1;
    screens[0] = SCREEN(2);
    screens[3] = SCREEN(4);                   /* CENTER_SCREEN_BOARD1 */
    mask = 0xb;
    break;
  case CENTER_LAYOUT_PAPER0:
  case CENTER_LAYOUT_PAPER1:
  case CENTER_LAYOUT_PAPER2:
  case CENTER_LAYOUT_PAPER3: {
    int paper = 0;
    switch (layout - CENTER_LAYOUT_PAPER0) {
    case 0: paper = CENTER_SCREEN_PAPER0; break;
    case 1: paper = CENTER_SCREEN_PAPER1; break;
    case 2: paper = CENTER_SCREEN_PAPER2; break;
    case 3: paper = CENTER_SCREEN_PAPER3; break;
    }
    hasHeading = 1;
    hasText = 1;
    screens[0] = SCREEN(3);
    screens[3] = b + 0x8cc + paper * 0x14;
    screens[2] = TEXT_SCREEN;
    mask = 0xf;
    break;
  }
  case CENTER_LAYOUT_BOARD1:
    hasHeading = 1;
    hasText = 1;
    screens[0] = SCREEN(2);
    screens[3] = SCREEN(4);
    screens[2] = TEXT_SCREEN;
    mask = 0xf;
    break;
  case CENTER_LAYOUT_BOARD2:
    hasHeading = 1;
    screens[0] = SCREEN(2);
    screens[3] = SCREEN(5);                   /* CENTER_SCREEN_BOARD2 */
    screens[2] = TEXT_SCREEN;
    mask = 0xf;
    break;
  case CENTER_LAYOUT_FRIENDS:
    hasHeading = 1;
    screens[0] = SCREEN(2);
    screens[3] = SCREEN(6);                   /* CENTER_SCREEN_BOARD5 */
    screens[2] = TEXT_SCREEN;
    mask = 0xf;
    break;
  case CENTER_LAYOUT_DESK:
    hasHeading = 1;
    screens[0] = SCREEN(2);
    screens[2] = TEXT_SCREEN;
    mask = 7;
    break;
  case CENTER_LAYOUT_SHELF:
    mask = 0xf;
    DISPLAY(BG2_CHAR_BASE) = 5;
    DISPLAY(BG1_UNKNOWN) = 1;
    storeTabs = 1;
    screens[0] = SCREEN(2);
    if (SCENE->ownShelf != 0)
      screens[3] = b + 0xad4;                 /* frameMine */
    else
      screens[3] = b + 0xae8;                 /* frameOther */
    everyFrame[2] = 1;
    DISPLAY(PRIORITY_68) = 0;
    DISPLAY(PRIORITY_70) = 1;
    DISPLAY(PRIORITY_6C) = 2;
    DISPLAY(PRIORITY_64) = 3;
    break;
  case CENTER_LAYOUT_CRATES:
    mask = 0xf;
    screens[0] = SCREEN(2);
    DISPLAY(BG1_UNKNOWN) = 1;
    DISPLAY(BG2_UNKNOWN) = 1;
    screens[3] = gCenterCrateOwner == CENTER_CRATE_OWN ? SCREEN(14) : SCREEN(15); /* BOX_MINE, BOX_OTHER */
    hasText = 1;
    screens[2] = TEXT_SCREEN;
    ShowBoardPaper(scene, 1);
    DISPLAY(PRIORITY_68) = 0;
    DISPLAY(PRIORITY_6C) = 1;
    DISPLAY(PRIORITY_70) = 2;
    DISPLAY(PRIORITY_64) = 3;
    break;
  case CENTER_LAYOUT_STORE_MENU:
    hasText = 1;
    screens[3] = SCREEN(22);                  /* CENTER_SCREEN_NTD */
    screens[2] = TEXT_SCREEN;
    mask = 0xe;
    break;
  case CENTER_LAYOUT_STORE_T3:
    hasText = 1;
    screens[3] = SCREEN(23);                  /* CENTER_SCREEN_NTD_T3 */
    screens[2] = TEXT_SCREEN;
    mask = 0xe;
    break;
  case CENTER_LAYOUT_STORE_H0:
  case CENTER_LAYOUT_STORE_N0:
  case CENTER_LAYOUT_STORE_T0:
    mask = 0xf;
    switch (layout) {
    case CENTER_LAYOUT_STORE_H0:
      screens[0] = SCREEN(16);                /* CENTER_SCREEN_NTD_H0 */
      break;
    case CENTER_LAYOUT_STORE_N0:
      screens[0] = SCREEN(18);                /* CENTER_SCREEN_NTD_N0 */
      break;
    case CENTER_LAYOUT_STORE_T0:
      screens[0] = SCREEN(20);                /* CENTER_SCREEN_NTD_T0 */
      break;
    }
    hasText = 1;
    screens[2] = TEXT_SCREEN;
    everyFrame[3] = 1;
    everyFrame[2] = 1;
    DISPLAY(PRIORITY_68) = 0;
    DISPLAY(PRIORITY_64) = 1;
    DISPLAY(PRIORITY_6C) = 2;
    DISPLAY(PRIORITY_70) = 3;
    break;
  case CENTER_LAYOUT_STORE_N2:
    hasText = 1;
    screens[3] = SCREEN(24);                  /* CENTER_SCREEN_NTD_N2 */
    screens[2] = TEXT_SCREEN;
    DISPLAY(PRIORITY_68) = 0;
    DISPLAY(PRIORITY_64) = 1;
    DISPLAY(PRIORITY_6C) = 2;
    DISPLAY(PRIORITY_70) = 3;
    mask = 0xe;
    break;
  case CENTER_LAYOUT_NAME:
    screens[0] = SCREEN(2);
    screens[3] = SCREEN(7);                   /* CENTER_SCREEN_BOARD7 */
    mask = 0xb;
    break;
  case CENTER_LAYOUT_NAME_AND_CODE:
    hasText = 1;
    screens[0] = SCREEN(2);
    screens[3] = SCREEN(8);                   /* CENTER_SCREEN_BOARD3 */
    screens[2] = TEXT_SCREEN;
    mask = 0xf;
    break;
  case CENTER_LAYOUT_CODE:
    screens[0] = SCREEN(2);
    screens[3] = SCREEN(9);                   /* CENTER_SCREEN_BOARD4 */
    mask = 0xb;
    break;
  case CENTER_LAYOUT_NOTICE0:
  case CENTER_LAYOUT_NOTICE1:
    hasText = 1;
    screens[0] = b + 0x8cc + (layout - CENTER_LAYOUT_NOTICE0) * 0x14; /* CENTER_SCREEN_ATTENTION0, 1 */
    screens[2] = TEXT_SCREEN;
    mask = 7;
    textPalette = 0xa;
    break;
  }
  DISPLAY(DISPLAY_LAYERS) = mask | SCREEN_LAYER_OBJ;
  if (mask & 1)
    enabled[0] = 1;
  if (mask & 2)
    enabled[1] = 1;
  if (mask & 4)
    enabled[2] = 1;
  if (mask & 8)
    enabled[3] = 1;
  if (mask & 2)
    FillTilemapRange(layers + sizeof(BgLayer), 0);  /* BG1, the window */
  if (hasText) {
    b[0xb84] = 1;                             /* buffer28B74.visible */
    FillTilemapRange(TEXT_SCREEN, 0);
    FillTilemapSequence(TEXT_SCREEN, 0, 0, (u16)((textPalette << 12) | 1), 0x20, 0x14);
  }
  if (storeTabs) {
    /* the shelf's own frame: its name plate is drawn as text tiles */
    screens[3][0x10] = 1;
    FillTilemapSequence(screens[3], 0, 0, 0xd3e0, 0x10, 2);
  }
  for (int i = 0; i < 4; i++) {
    if (screens[i] != 0)
      CopyScreenToLayer(scene, i, screens[i]);
    u8 on = enabled[i];
    ((u8 *)gBgLayers)[i * 0x14 + 0x10] = on;
    b[0xd24 + i] = (on != 0 && everyFrame[i] != 0) ? 1 : 0; /* uploadLayer */
  }
  if (hasHeading)
    DrawBoardHeading(scene);
}
