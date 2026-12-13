/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SlideShipList ov016_021e2a0c_usa_loadtypes
#define StartWidgetMotionDefault target_0200d75c
#define StartWidgetMotion target_0200d78c
#define UpdateAnimationTimer target_0200d814
/* NAMES END */
#include "wwdiy/ship_screen.h"

extern int StartWidgetMotionDefault();
extern int StartWidgetMotion();
extern int UpdateAnimationTimer();

/* Slides a list in from x -255 over 12 frames (`in` set) or out from its
 * x to -255 over 8 frames (the last keyframe with value 254), and clears
 * motion flag bit 0. */
void SlideShipList(ShipScreen *ship, ShipList *list, unsigned int in)
{
    UpdateAnimationTimer(list->motion);
    if (in)
    {
        StartWidgetMotionDefault(list->motion, 0, -0x1, -0xff, 0, 4);
        StartWidgetMotionDefault(list->motion, 12, -0x1, 0, 0, 0);
    }
    else
    {
        StartWidgetMotionDefault(list->motion, 0, -0x1, list->motionX, 0, 2);
        StartWidgetMotion(list->motion, 8, -0x1, -0xff, 0, 0, 254);
    }
    list->motionFlags = list->motionFlags & ~0x1u;
    return;
}
