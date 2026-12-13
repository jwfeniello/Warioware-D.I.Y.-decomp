/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallReleaseSceneResources_021dfc24 ov014_021dee10_usa_m2c
#define ShowComicHomeHeader ov014_021def28_usa_m2c
#define HideComicHomeHeader ov014_021def00_usa_m2c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define ActivateButtonAndPlaySound target_02037bd4
#define ReleaseComicHomeResources target_021dfc24
/* NAMES END */
#include "wwdiy/comic_home.h"
typedef unsigned int u32;
typedef int s32;

void MoveWidgetToAbsolutePositionAlt(SceneList *list, s32 x, s32 y, s32 frames, s32 easing);
void ActivateButtonAndPlaySound(ComicHome *home, MenuSprite *button, s32, s32, s32);
void ReleaseComicHomeResources(ComicHome *home);
/* It takes only the scene; the retail call passes the button too. */
void target_021e0084(ComicHome *home, MenuSprite *button);

/* The header bar's rest position and its position while hidden, and the
 * motion's length and easing (probably). */
#define HEADER_SHOWN_Y 0
#define HEADER_HIDDEN_Y (-0x20)
#define HEADER_MOVE_FRAMES 8
#define HEADER_MOVE_EASING 4

/* The Quit button (COMIC_CB_PRESS_QUIT, proposed PressQuitComicHome):
 * plays the button's press and asks to quit (AskQuitComicHome). */
void ov014_021dfdac_usa_m2c(ComicHome *home, MenuSprite *button) {
    ActivateButtonAndPlaySound(home, button, 0, 1, 0);
    target_021e0084(home, button);
}

/* Virtual slot 12 of the scene: releases what the setup loaded. */
void CallReleaseSceneResources_021dfc24(ComicHome *home) {
    ReleaseComicHomeResources(home);
}

/* Virtual slot 15: slides the header bar back to the top of the screen. */
void ShowComicHomeHeader(ComicHome *home) {
    MoveWidgetToAbsolutePositionAlt(&home->headerList, 0, HEADER_SHOWN_Y, HEADER_MOVE_FRAMES, HEADER_MOVE_EASING);
}

/* Virtual slot 14: slides the header bar up out of the screen. */
void HideComicHomeHeader(ComicHome *home) {
    MoveWidgetToAbsolutePositionAlt(&home->headerList, 0, HEADER_HIDDEN_Y, HEADER_MOVE_FRAMES, HEADER_MOVE_EASING);
}
