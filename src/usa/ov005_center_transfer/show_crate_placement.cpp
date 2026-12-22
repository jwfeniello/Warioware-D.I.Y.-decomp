#include "wwdiy/center.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_graphics.h"
struct Parent {
    int entry;
};
typedef void (Parent::*Callback)();
struct Derived : Parent {};
/* The last argument has another class: it was converted at the call. */
typedef void (Derived::*DerivedCallback)();
extern "C" {
extern Callback gNoCallback, gCenterSteps2[];
void SetSignalShown(CenterScene *, int, int),
    RunShelfPage(CenterScene *, int picking, int show, int first, int prepare,
                                       Callback placed, Callback, Callback, Callback, DerivedCallback),
    ShowHint(CenterScene *, int text, int);
}

/* Page function: the player's shelf with the product received from a crate
 * in the hand ("OK, let's put it on the shelf!", 0x070001). */
extern "C" void ShowCratePlacement(CenterScene *scene, int show, int first, int prepare) {
    SetSignalShown(scene, 1, 1);
    RunShelfPage(scene, 0, show, first, prepare,
                                       gCenterSteps2[CENTER_STEP_RETURN_TO_CRATE_FROM_PLACEMENT - 512],
                                       gNoCallback, gNoCallback, gNoCallback, gNoCallback);
    ShowHint(scene, GetMessageString(gMessageBank, CENTER_MESSAGE(0x01)), 0);
}
