/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SlideBoardOut ov005_021fba44_usa_context
#define ScrollTopNotice ov005_021fbc68_usa_context
#define gScreens target_020c94f4
#define ClampStoreValue target_021f384c
#define IsBoardOnPaper target_021fbc44
/* NAMES END */
/* gScreens as an int: with its own type the compiler moves the two stores of
 * ScrollTopNotice together. */
#define target_020c94f4 gScreensTyped
#include "wwdiy/center_exchange.h"
#undef target_020c94f4
#define gScreenWords target_020c94f4
extern int gScreenWords;

 ClampStoreValue();
#define SUB_BG3_SCROLL 0x1F4           /* gScreens[SCREEN_SUB].bgScroll[3] */
extern int IsBoardOnPaper();    /* the page lies on its own paper */

/* Slides the page out: the paper and the crate go back along their motion,
 * and the board with them unless the page lay on a paper over it. */
void SlideBoardOut(CenterScene *scene) {
    scene->paperList.motion[8] = (unsigned char) (scene->paperList.motion[8] & ~CENTER_MOTION_FORWARD);
    scene->crateList.motion[8] = (unsigned char) (scene->crateList.motion[8] & ~CENTER_MOTION_FORWARD);
    if (IsBoardOnPaper(scene) == 0) {
        scene->boardList.motion[8] = (unsigned char) (scene->boardList.motion[8] & ~CENTER_MOTION_FORWARD);
    }
}

/* After each frame of the clipboard on the top screen: scrolls its picture on
 * sub BG3 along with the list, while the list is shown. */
int * ScrollTopNotice(CenterScene *scene, MenuSprite *list) {
    int x;
    int y;
    unsigned int display;

    display = (unsigned int) (list->flags << 0x1C) >> 0x1F;
    if (display != 0) {
        x = 0 - list->motionX;
        y = 0 - list->motionY;
        ClampStoreValue(&y, -0xC0, 0xC0);
        ClampStoreValue(&x, -0xFF, 0xFF);
        display = (unsigned int) &gScreenWords;
        *(int *) ((unsigned char *) (unsigned int) &gScreenWords + SUB_BG3_SCROLL) = x;
        *(int *) ((unsigned char *) (unsigned int) &gScreenWords + SUB_BG3_SCROLL + 4) = y;
    }
    return (int *) display;
}
