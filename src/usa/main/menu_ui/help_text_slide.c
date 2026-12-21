#include "wwdiy/menu_ui.h"

void FillTilemapSequence();
void JumpObjectMotionToEnd();
void SetMotionReverse();
void FillHelpTextAhead();
void ClampInt_02038110();
void DrawPromptText();
/* gScreens[SCREEN_SUB].bgScroll[1][1] as a symbol of its own: the y scroll
 * of sub BG1, where the message bar's text is. */
extern int SlideBarTextLayer_bss_020c96dc;
#define SUB_BG1_SCROLL_Y gScreens[SCREEN_SUB].bgScroll[1][1]
#define BAR_HIDDEN_SCROLL (-32)
/* SceneBase.widgets[1], the help text's widget; 0xD4C in the scene. */
#define WIDGET_MOTION_FLAGS(widget) (((unsigned char *)(widget))[0x2C]) /* MenuSprite.motionFlags */
#define HELP_WIDGET(scene) ((scene) + 0xD4C)

/* Draws the one-line text over an image (DrawPromptText) and puts its
 * characters on rows 0-2 of main BG2; the widget that scrolls that layer
 * (widgets[0]) starts its motion (motion byte 8 bit 0). */
void DrawPromptTextLayer(SceneBase *scene) {
    DrawPromptText();
    FillTilemapSequence(&gMainBg2, 0, 0, 0x330, 0x20, 3);
    WIDGET_MOTION_FLAGS(&scene->widgets[0]) = (unsigned char)((WIDGET_MOTION_FLAGS(&scene->widgets[0]) & ~1) | 1);
}

/* Slides the scene's second widget (help text) into view. */
void SlideHelpTextIn(int scene) {
    SetMotionReverse(HELP_WIDGET(scene), 1);
}

/* Slides it out again. */
void SlideHelpTextOut(int scene) {
    SetMotionReverse(HELP_WIDGET(scene), 0);
}

/* Puts it at the end of its movement at once. */
void FinishHelpTextSlide(int scene) {
    JumpObjectMotionToEnd(HELP_WIDGET(scene));
}

/* Moves the message bar's text layer 2 pixels a frame: out of view
 * (scroll -32) while the scene's byte 0x24C5 is set, else back (0). */
void SlideBarTextLayer(SceneBase *scene) {
    int step;

    if (scene->unknown24C5 != 0) {
        step = -2;
    } else {
        step = 2;
    }
    SUB_BG1_SCROLL_Y = SUB_BG1_SCROLL_Y + step;
    ClampInt_02038110(&SlideBarTextLayer_bss_020c96dc, BAR_HIDDEN_SCROLL, 0);
}

/* Draws the next characters of the scrolling help text. */
void UpdateHelpTextAhead(SceneBase *scene) {
    FillHelpTextAhead(scene->helpText);
}
