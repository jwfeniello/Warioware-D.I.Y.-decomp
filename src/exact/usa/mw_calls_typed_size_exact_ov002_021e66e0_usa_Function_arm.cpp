/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetViewDisplay ov002_021e66e0_usa_Function
#define gScreens target_020c94f4
#define ApplyDisplaySettings target_02003e9c
#define StartMenuZoom target_021eb2c8
/* NAMES END */
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
extern "C" {
void ApplyDisplaySettings(void *);
void StartMenuZoom(void *, int, u32, int);
/* gScreens (ScreenSettings[2] in wwdiy/scene.h: main at 0, sub at 0x128)
 * as one structure with the words this code sets; each is named after its
 * screen and offset in ScreenSettings. Not the shared type: this source
 * keeps its own layout from matching. */
struct ShopScreens {
    u32 pad000[1];
    u32 main04;          /* 0x004 */
    u32 pad008[2];
    u32 mainLayers;      /* 0x010 ScreenSettings.layers */
    u32 pad014[8];
    u32 main34;          /* 0x034 */
    u32 pad038[4];
    u32 main48;          /* 0x048 */
    u32 main4C;          /* 0x04C */
    u32 pad050[4];
    u32 main60;          /* 0x060 */
    u32 pad064[2];
    u32 main6C;          /* 0x06C */
    u32 main70;          /* 0x070 */
    u32 pad074[6];
    u32 main8C;          /* 0x08C with 0x90: probably BG2's affine position */
    u32 main90;
    u32 pad094[6];
    u32 mainAC;          /* 0x0AC with 0xB0: the same (ComputeWidgetAbsoluteBounds) */
    u32 mainB0;
    u32 pad0b4[4];
    u32 mainBg2X;        /* 0x0C4 bgScroll[2] */
    u32 mainBg2Y;
    u32 mainBg3X;        /* 0x0CC bgScroll[3] */
    u32 mainBg3Y;
    u32 pad0d4[25];
    u32 subLayers;       /* 0x138 sub + 0x10 */
    u32 pad13c[4];
    u32 sub24;           /* 0x14C */
    u32 pad150[2];
    u32 sub30;           /* 0x158 */
    u32 pad15c[6];
    u32 sub4C;           /* 0x174 */
    u32 pad178[6];
    u32 sub68;           /* 0x190 */
    u32 pad194[1];
    u32 sub70;           /* 0x198 */
    u32 pad19c[18];
    u32 subBg1X;         /* 0x1E4 bgScroll[1] */
    u32 subBg1Y;
    u32 pad1ec[2];
    u32 subBg3X;         /* 0x1F4 bgScroll[3] */
    u32 subBg3Y;
    u32 pad1fc[4];
    u32 subE4;           /* 0x20C */
    u32 pad210[1];
    u32 subEC;           /* 0x214 */
    u32 pad218[9];
    u32 sub114;          /* 0x23C */
};
extern ShopScreens gScreens;
}

/* Sets the display registers kept in gScreens for `view` (enum ShopView;
 * 5-7 the views entered as 5 + gShopOption) on the sub screen when
 * `subScreen` is set and on the main screen when `mainScreen` is set, then
 * applies them (ApplyDisplaySettings). Views 2-3 put the slot widget's
 * motion x (scene + 0x18098) at 255, and on the main screen zoom back to
 * 1.0 when the zoom (ShopScene.zoom, scene + 0x2DC7C) is not 1.0. Called
 * by InitRecordMenuScene and the start routines. */
extern "C" void SetViewDisplay(void *scene, int view, int subScreen, int mainScreen)
{
    ShopScreens *g = &gScreens;
    if (subScreen) {
        switch (view) {
        case 0:
            g->sub24 = 2; g->sub4C = 2; g->subLayers |= 1; g->sub30 = 1; g->sub68 = 2; g->sub70 = 1;
            g->subBg1X = 0; g->subBg1Y = 0; g->subBg3X = 0; g->subBg3Y = 0; g->sub114 = 0;
            break;
        case 1:
            g->sub24 = 1; g->subLayers = (g->subLayers & ~0xa) | 1; g->sub30 = 5; g->sub68 = 1; g->sub70 = 2;
            g->subBg1X = 0; g->subBg1Y = 0; g->sub114 = 0;
            break;
        case 2: case 3:
            g->sub24 = 1; g->subE4 = 0; g->subEC = 0xff; g->subBg1X = 0; g->subBg1Y = 0; g->sub114 = 0;
            *(u16 *)((u8 *)scene + 0x18098) = 0xff;
            break;
        case 4: case 5:
            g->sub24 = 1; g->sub114 = 0;
            break;
        case 6:
            g->sub24 = 0; g->subE4 = 0; g->subEC = 0xff; g->subBg1X = 0; g->subBg1Y = 0; g->sub114 = 0;
            break;
        case 7:
            g->sub24 = 1; g->sub114 = 0;
            break;
        }
    }
    if (mainScreen) {
        switch (view) {
        case 0: case 1:
            g->main04 = 2; g->mainLayers = (g->mainLayers & ~4) | 1;
            break;
        case 2: case 3: {
            g->main04 = 2; g->mainLayers = (g->mainLayers & ~1) | 0xc; g->main6C = 2; g->main70 = 1; g->main48 = 5; g->main60 = 3;
            g->main8C = 0; g->main90 = 0; g->mainAC = 0; g->mainB0 = 0; g->mainBg2X = 0; g->mainBg2Y = 0; g->mainBg3X = 0; g->mainBg3Y = 0;
            u32 zoom = *(u32 *)((u8 *)scene + 0x2dc7c);
            if (zoom != 0x1000) StartMenuZoom(scene, 0x1000, zoom, view);
            break;
        }
        case 4:
            g->main04 = 0; g->mainLayers |= 0xd; g->main34 = 1; g->main48 = 3; g->mainBg3X = 0; g->mainBg3Y = 0;
            break;
        case 5:
            g->main04 = 0; g->main70 = 0; g->mainLayers |= 0xd; g->main4C = 1; g->main48 = 1; g->main60 = 3;
            /* fallthrough */
        case 6:
            g->main04 = 0;
            break;
        case 7:
            g->main04 = 0; g->mainLayers |= 0xd; g->main6C = 1; g->main70 = 2; g->main34 = 2; g->main4C = 1; g->main48 = 1; g->main60 = 4;
            g->mainBg2X = 0; g->mainBg2Y = 0xc0; g->mainBg3X = 0; g->mainBg3Y = 0x18;
            break;
        }
    }
    ApplyDisplaySettings(g);
}
