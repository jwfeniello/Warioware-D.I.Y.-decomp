/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HideCase main_0204263c_usa_m2c_consensus_sweep_sp2p4_aggregate
#define gNoCallback target_020bfc00
#define ClearMotion target_0200d814
#define ScrollCase target_02040d04
/* NAMES END */
#include "wwdiy/menu_ui.h"

/* Callbacks are copied as two words. */
typedef struct { unsigned int word[2]; } CallbackWords;
#define CLEAR_CALLBACK(callback) (*(CallbackWords *)&(callback) = *(const CallbackWords *)&gNoCallback)
extern int gNoCallback;
void ClearMotion(void *motion);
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
