#include "wwdiy/center.h"
#include "wwdiy/decls/ov005_center_transfer.h"
class Listener;
typedef void (Listener::*Callback)();
extern "C" {
extern Callback gNoCallback;
void HideNote(CenterScene *), HideFooterButtons(CenterScene *),
    SetPage(CenterScene *, Callback page, int first),
    StartCenterFadeIn(CenterScene *, Callback done);
}

/* Behind the dark screen: changes from the open crate to the page `next`,
 * as returned to, with only OK among the buttons, and fades in. */
extern "C" void
ChangePageFromCrate(CenterScene *scene, Callback next) {
    HideNote(scene);
    HideFooterButtons(scene);
    SetFooterButton(scene, CENTER_BUTTON_OK, 1, 1);
    SetPage(scene, next, 0);
    StartCenterFadeIn(scene, gNoCallback);
}
