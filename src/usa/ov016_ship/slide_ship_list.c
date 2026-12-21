#include "wwdiy/ship_screen.h"

extern int PushShownMotionKeyframe();
extern int PushMotionKeyframe();
extern int ClearMotion();

/* Slides a list in from x -255 over 12 frames (`in` set) or out from its
 * x to -255 over 8 frames (the last keyframe with value 254), and clears
 * motion flag bit 0. */
void SlideShipList(ShipScreen *ship, ShipList *list, unsigned int in)
{
    ClearMotion(list->motion);
    if (in)
    {
        PushShownMotionKeyframe(list->motion, 0, -0x1, -0xff, 0, 4);
        PushShownMotionKeyframe(list->motion, 12, -0x1, 0, 0, 0);
    }
    else
    {
        PushShownMotionKeyframe(list->motion, 0, -0x1, list->motionX, 0, 2);
        PushMotionKeyframe(list->motion, 8, -0x1, -0xff, 0, 0, 254);
    }
    list->motionFlags = list->motionFlags & ~0x1u;
    return;
}
