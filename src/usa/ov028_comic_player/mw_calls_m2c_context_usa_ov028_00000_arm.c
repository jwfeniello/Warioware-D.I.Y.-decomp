/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetBgScrollFromControlY ov028_021df478_usa_context
#define ShowNextComicPageOnA ov028_021df240_usa_context
#define gKeyInput target_020c975c
#define GetAbsoluteY target_0200eeec
#define ShowNextComicPage target_021df270
#define gScreens target_020c94f4
/* NAMES END */
#include "wwdiy/comic_player.h"

/* Declared without a prototype, as the generated source had it. */
 ShowNextComicPage();
/* gKeyInput (data_020c975c): +4 holds the keys newly pressed this frame,
 * probably; bit 0 is A. */
extern unsigned char gKeyInput[];
#define KEY_INPUT_PRESSED 4
#define KEY_A 1
extern int GetAbsoluteY();

/* COMIC_STEP_SCROLL, a control's step: scrolls BG2 of both screens with the
 * control's y, the sub screen to -y and the main screen 192 lines below
 * it, so the picture moves across the two screens. */
void SetBgScrollFromControlY(int scene, int control) {
    gScreens[SCREEN_SUB].bgScroll[2][1] = (int) (0 - GetAbsoluteY((void *) control));
    gScreens[SCREEN_MAIN].bgScroll[2][1] = (int) (0 - (GetAbsoluteY((void *) control) - 0xC0));
}

/* COMIC_STEP_KEY_NEXT, a sprite's step: while the sprite is visible, the
 * A button shows the next page as a touch would. */
void ShowNextComicPageOnA(ComicPlayer *scene, MenuSprite *sprite) {
    if (((unsigned) (sprite->flags << 0x1C) >> 0x1F) == 0) {
        return;
    }
    if (!(*(int *)(gKeyInput + KEY_INPUT_PRESSED) & KEY_A)) {
        return;
    }
    ShowNextComicPage(scene, (void *) sprite);
}
