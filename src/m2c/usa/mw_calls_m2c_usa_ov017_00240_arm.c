/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FadeOutScreen_021f7604 ov017_021f7604_usa_m2c
#define FadeInScreen_021f762c ov017_021f762c_usa_m2c
#define RefreshSelectedObjectAnimationInfo ov017_021f7424_usa_m2c
#define CallReleaseGraphicsEditorResources_021f88f8 ov017_021f75c0_usa_m2c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define CallInitializeScenePromptControls target_0203566c
#define ReleaseGraphicsEditorResources_021f88f8 target_021f88f8
#define GetObjectAnimationByte target_02030fec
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
void ReleaseGraphicsEditorResources_021f88f8();
extern GraphicsAppState target_021cad24;
extern s32 target_021a2c64; /* object chosen on this screen */
extern s32 target_021a2c68; /* mode of this screen, 0 or 1 here */
s8 GetObjectAnimationByte();
u32 GetObjectFrameTileCount();

/* Slides the panel at 0x8F50 up by 32 pixels over 8 frames. */
void FadeOutScreen_021f7604(GraphicsObjectMenu *menu) {
    MoveWidgetToAbsolutePositionAlt(&menu->slidePanel, 0, -0x20, 8, 4);
}

/* Slides the same panel back to y 0. */
void FadeInScreen_021f762c(GraphicsObjectMenu *menu) {
    MoveWidgetToAbsolutePositionAlt(&menu->slidePanel, 0, 0, 8, 4);
}

/* Caches the chosen object's size (0 in mode 0) and the 16x16 cells one of
 * its frames uses, then calls the refresh at 021f76dc. */
void RefreshSelectedObjectAnimationInfo(GraphicsObjectMenu *menu) {
    CallInitializeScenePromptControls();
    switch (target_021a2c68) {
    case 0:
        menu->objectSize = 0;
        break;
    case 1:
        menu->objectSize = GetObjectAnimationByte(target_021cad24.game, target_021a2c64);
        break;
    }
    menu->frameCost = GetObjectFrameTileCount(target_021cad24.game, target_021a2c64);
    target_021f76dc(menu);
}

void CallReleaseGraphicsEditorResources_021f88f8(void) {
    ReleaseGraphicsEditorResources_021f88f8();
}
