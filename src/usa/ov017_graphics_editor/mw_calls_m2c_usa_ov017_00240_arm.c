/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SlideOutList8F50 ov017_021f7604_usa_m2c
#define SlideInList8F50 ov017_021f762c_usa_m2c
#define RefreshSelectedObjectAnimationInfo ov017_021f7424_usa_m2c
#define CallReleaseGraphicsEditorResources_021f88f8 ov017_021f75c0_usa_m2c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define ReleaseObjectMenuResources target_021f88f8
#define gSaveManagerHigh target_021cad24
#define gGraphicsMenuObject target_021a2c64
#define CallInitializeScenePromptControls target_0203566c
#define gGraphicsObjectExisted target_021a2c68
#define GetObjectSize target_02030fec
#define GetObjectFrameTileCount target_0203127c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/graphics_editor.h"

void MoveWidgetToAbsolutePositionAlt();
void CallInitializeScenePromptControls();
void target_021f76dc();
void ReleaseObjectMenuResources();
extern GraphicsAppState gSaveManagerHigh;
extern s32 gGraphicsMenuObject; /* object chosen on this screen */
extern s32 gGraphicsObjectExisted; /* mode of this screen, 0 or 1 here */
s8 GetObjectSize();
u32 GetObjectFrameTileCount();

/* Slides the panel at 0x8F50 up by 32 pixels over 8 frames. */
void SlideOutList8F50(GraphicsObjectMenu *menu) {
    MoveWidgetToAbsolutePositionAlt(&menu->slidePanel, 0, -0x20, 8, 4);
}

/* Slides the same panel back to y 0. */
void SlideInList8F50(GraphicsObjectMenu *menu) {
    MoveWidgetToAbsolutePositionAlt(&menu->slidePanel, 0, 0, 8, 4);
}

/* Caches the chosen object's size (0 in mode 0) and the 16x16 cells one of
 * its frames uses, then calls the refresh at 021f76dc. */
void RefreshSelectedObjectAnimationInfo(GraphicsObjectMenu *menu) {
    CallInitializeScenePromptControls();
    switch (gGraphicsObjectExisted) {
    case 0:
        menu->objectSize = 0;
        break;
    case 1:
        menu->objectSize = GetObjectSize(gSaveManagerHigh.game, gGraphicsMenuObject);
        break;
    }
    menu->frameCost = GetObjectFrameTileCount(gSaveManagerHigh.game, gGraphicsMenuObject);
    target_021f76dc(menu);
}

/* Calls ReleaseObjectMenuResources with the arguments this
 * function received (they stay in the registers). */
void CallReleaseGraphicsEditorResources_021f88f8(void) {
    ReleaseObjectMenuResources();
}
