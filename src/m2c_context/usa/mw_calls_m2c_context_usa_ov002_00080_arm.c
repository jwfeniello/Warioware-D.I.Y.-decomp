/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadMonitorTilemaps ov002_021e5810_usa_context
#define SetScrollOffsetFromWidget ov002_021e5984_usa_context
#define SetBgScrollFromControlX ov002_021e5358_usa_context
#define SetBgScrollFromObjectPos ov002_021e53e0_usa_context
#define gScreens target_020c94f4
#define GetAbsoluteX target_0200eed4
#define LoadScreenTilemap target_02009380
#define GetAbsoluteY target_0200eeec
#define LoadTwoResources target_0200136c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/shop.h"

/* Declared without prototypes, as the matched code was compiled. */
 LoadTwoResources();
 LoadScreenTilemap();
extern M2C_UNK target_021f2568; /* "ShopMonitorM.NSCR" */
extern M2C_UNK target_021f257c; /* "ShopMonitorL0.NSCR" */
extern s32 GetAbsoluteX();
extern s32 GetAbsoluteY();
extern s32 target_021f2414;     /* "Menu/Shop" */

/* Step that loads the monitor's tilemaps into main BG2 over two frames:
 * the sprite's id counts the frames (0 ShopMonitorM, 1 ShopMonitorL0). */
void LoadMonitorTilemaps(ShopScene *scene, s32 sprite) {
    u8 frame;

    LoadTwoResources(&target_021f2414);
    frame = ((MenuSprite *) sprite)->id;
    switch (frame) {
    case 0:
        LoadScreenTilemap(&gMainBg2, (s32) &target_021f2568, 0, 0);
        break;
    case 1:
        LoadScreenTilemap(&gMainBg2, (s32) &target_021f257c, 0, 0);
        break;
    }
    ((MenuSprite *) sprite)->id = (u8) (((MenuSprite *) sprite)->id + 1);
}

/* Step: shows main BG3 and scrolls it against the widget's position. */
void SetScrollOffsetFromWidget(ShopScene *scene, s32 widget) {
    gScreens[SCREEN_MAIN].layers = (s32) (gScreens[SCREEN_MAIN].layers | SCREEN_LAYER_BG3);
    gScreens[SCREEN_MAIN].bgScroll[3][0] = (s32) (0 - GetAbsoluteX((void *) widget));
    gScreens[SCREEN_MAIN].bgScroll[3][1] = (s32) (0 - GetAbsoluteY((void *) widget));
}

/* Step: shows sub BG1 (layer bit 2) and scrolls it in x against the
 * control's position. */
void SetBgScrollFromControlX(ShopScene *scene, s32 control) {
    gScreens[SCREEN_SUB].layers = (s32) (gScreens[SCREEN_SUB].layers | 2);
    gScreens[SCREEN_SUB].bgScroll[1][0] = (s32) (0 - GetAbsoluteX((void *) control));
    gScreens[SCREEN_SUB].bgScroll[1][1] = 0;
}

/* Step: shows sub BG1 and BG3 and scrolls both against the object's
 * position. */
void SetBgScrollFromObjectPos(ShopScene *scene, s32 object) {
    s32 y;

    gScreens[SCREEN_SUB].layers = (s32) (gScreens[SCREEN_SUB].layers | (2 | SCREEN_LAYER_BG3));
    gScreens[SCREEN_SUB].bgScroll[1][0] = (s32) (0 - GetAbsoluteX((void *) object));
    y = 0 - GetAbsoluteY((void *) object);
    gScreens[SCREEN_SUB].bgScroll[1][1] = y;
    gScreens[SCREEN_SUB].bgScroll[3][0] = (s32) gScreens[SCREEN_SUB].bgScroll[1][0];
    gScreens[SCREEN_SUB].bgScroll[3][1] = y;
}
