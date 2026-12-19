/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SlideCaseOut main_02042710_usa_m2c_sweep_sp2p4_aggregate
#define PushShownMotionKeyframe target_0200d75c
#define gCaseCallbacks target_020c1ff8
#define ClearMotion target_0200d814
/* NAMES END */
#include "wwdiy/menu_ui.h"

/* Callbacks are copied as two words. */
typedef struct { unsigned int word[2]; } CallbackWords;
int PushShownMotionKeyframe();
int ClearMotion();
extern unsigned char gCaseCallbacks[];
#define CASE_CALLBACK(i) (*(const CallbackWords *)(gCaseCallbacks + (i) * 8))
#define CASE_CB_SCROLL 2           /* gCaseCallbacks: the step of a slide */
#define CASE_CB_SCROLL_DONE 3      /* and its end */
#define CASE_MOTION_X(box) (*(short *)&(box)->list.motion[0x14]) /* MenuSprite.motionX */
#define CASE_SLIDE_FRAMES 8

/* Slides the case out to the right edge in 8 frames. */
void SlideCaseOut(CreationCase *box) {
    ClearMotion(box->list.motion);
    PushShownMotionKeyframe(box->list.motion, 0, -1, CASE_MOTION_X(box), 0, 2);
    PushShownMotionKeyframe(box->list.motion, CASE_SLIDE_FRAMES, -1, 0xFF, 0, 0);
    *(CallbackWords *)&box->list.step = CASE_CALLBACK(CASE_CB_SCROLL);
    *(CallbackWords *)&box->list.done = CASE_CALLBACK(CASE_CB_SCROLL_DONE);
}
