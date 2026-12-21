#include "wwdiy/menu_ui.h"

int PushShownMotionKeyframe();
int ClearMotion();
/* The case's callback table (data_020c1ff8): [0] ApplyLayerScrollAndClip,
 * [1] ApplyLayerScrollAndInvokeCallback. */
extern SceneCallback gCaseCallbacks[];

/* Slides the case in: its motion moves it from x offset 255 to 0 in 8
 * frames, the BG layer following it every frame (step
 * ApplyLayerScrollAndClip), and calls onScroll at the end (done
 * ApplyLayerScrollAndInvokeCallback). StartWidgetFadeInAnimation is the
 * way back. Despite the name nothing fades. */
void SlideCaseIn(CreationCase *box) {
    ClearMotion(box->list.motion);
    PushShownMotionKeyframe(box->list.motion, 0, -1, 0xFF, 0, 4);
    PushShownMotionKeyframe(box->list.motion, 8, -1, 0, 0, 0);
    box->list.step = gCaseCallbacks[0];
    box->list.done = gCaseCallbacks[1];
}
