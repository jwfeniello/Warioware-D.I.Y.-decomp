#include "wwdiy/menu_ui.h"
#include "wwdiy/decls/main_graphics.h"

/* Callbacks are copied as two words. */
typedef struct { unsigned int word[2]; } CallbackWords;
#define CLEAR_CALLBACK(callback) (*(CallbackWords *)&(callback) = *(const CallbackWords *)&gNoCallback)
extern int gNoCallback;
void ScrollCase(CreationCase *, CreationCase *);

/* The motion's x and y inside MenuList.motion (MenuSprite.motionX). */
#define CASE_MOTION_X(box) (*(short *)&(box)->list.motion[0x14])
#define CASE_MOTION_Y(box) (*(short *)&(box)->list.motion[0x16])
#define CASE_HIDDEN_X 0x100        /* just off the right edge */

/* Puts the case off the screen at once, without a slide or callbacks. */
void HideCase(CreationCase *box) {
    ClearMotion(box->list.motion);
    CASE_MOTION_X(box) = CASE_HIDDEN_X;
    CASE_MOTION_Y(box) = 0;
    ScrollCase(box, box);
    CLEAR_CALLBACK(box->list.step);
    CLEAR_CALLBACK(box->list.done);
}
