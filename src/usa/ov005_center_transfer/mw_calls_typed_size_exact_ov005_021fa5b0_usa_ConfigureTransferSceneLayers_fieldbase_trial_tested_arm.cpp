/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetTopScreen ov005_021fa5b0_usa_ConfigureTransferSceneLayers_v0
#define FillTilemapRange target_02008e20
#define SetControlVisibility target_0200ea20
#define CopyScreenToLayer target_021fa554
#define gScreens target_020c94f4
#define gBgLayers target_021a0ad0
/* NAMES END */
#include "wwdiy/center_exchange.h"
typedef unsigned char u8;

struct W {
    u8 b[0x170];
};

extern "C" {
void FillTilemapRange(void *, int);
void SetControlVisibility(u8 *, int);
void CopyScreenToLayer(u8 *scene, int layer, u8 *screen);
}
/* ScreenSettings fields of the sub screen, as offsets from gScreens. */
#define SUB_INT(offset) (*(int *)(display + (offset)))
#define SUB_LAYERS 0x138
#define SUB_BG0_CHAR_BASE 0x148
#define SUB_BG1_CHAR_BASE 0x158
#define SUB_BG2_CHAR_BASE 0x170
#define SUB_BG3_CHAR_BASE 0x188

/* Sets the top screen to a layout (enum CenterTopLayout): the hall with the
 * friend code's clipboard behind it (roster), the hall with the message bar,
 * or the sky and the street of a delivery. The visible layers are copied to
 * VRAM; only the message bar's text layer is sent every frame. */
extern "C" void SetTopScreen(u8 *scene, int layout) {
#define SCENE ((CenterScene *)scene)
#define TOP_LAYOUT (*(int *)(scene + 0x28d14)) /* SCENE->topLayout compiles differently */
    u8 *display = (u8 *)gScreens;
    u8 *layers = (u8 *)gBgLayers;
    u8 *screens[8];
    u8 enabled[8], everyFrame[8];
    int previous = TOP_LAYOUT;
    int mask = 0;
    for (int i = 0; i < 8; ++i) {
        screens[i] = 0;
        enabled[i] = 0;
        everyFrame[i] = 0;
    }
    SUB_INT(SUB_BG0_CHAR_BASE) = 1;
    SUB_INT(SUB_BG1_CHAR_BASE) = 1;
    SUB_INT(SUB_BG2_CHAR_BASE) = 3;
    SUB_INT(SUB_BG3_CHAR_BASE) = 4;
    (*(int *)(scene + 0x28d1c))++; /* topScreenSets */
    TOP_LAYOUT = layout;
    switch (layout) {
    case CENTER_TOP_LAYOUT_ROSTER:
        screens[4] = (u8 *)&SCENE->roomScreens[CENTER_ROOM_HALL];
        screens[7] = (u8 *)&SCENE->roomScreens[CENTER_ROOM_BOARD6];
        mask = 13;
        break;
    case CENTER_TOP_LAYOUT_HALL:
        screens[4] = (u8 *)&SCENE->roomScreens[CENTER_ROOM_HALL];
        everyFrame[5] = 1;
        mask = 7;
        if (previous != TOP_LAYOUT)
            FillTilemapRange(layers + 5 * sizeof(BgLayer), 0);
        SUB_INT(SUB_BG1_CHAR_BASE) = 6;
        break;
    case CENTER_TOP_LAYOUT_STREET:
        screens[4] = (u8 *)&SCENE->roomScreens[CENTER_ROOM_SKY];
        screens[7] = (u8 *)&SCENE->roomScreens[CENTER_ROOM_STREET];
        mask = 9;
        break;
    }
    /* topSprites[CENTER_TOP_TRUCK]; the offset is built in this odd way */
    SetControlVisibility((u8 *)((W *)(scene + 0x3dc + 0x2400) + CENTER_TOP_TRUCK), 0);
    SUB_INT(SUB_LAYERS) = mask | SCREEN_LAYER_OBJ;
    if (mask & 1)
        enabled[4] = 1;
    if (mask & 2)
        enabled[5] = 1;
    if (mask & 4)
        enabled[6] = 1;
    if (mask & 8)
        enabled[7] = 1;
    for (int i = 4; i < 8; ++i) {
        if (screens[i])
            CopyScreenToLayer(scene, i, screens[i]);
        ((u8 *)gBgLayers)[i * 20 + 16] = enabled[i];
        scene[i + 0x28d24] = enabled[i] && everyFrame[i];
    }
}
