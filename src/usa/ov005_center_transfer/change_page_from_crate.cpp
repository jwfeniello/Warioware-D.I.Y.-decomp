#include "wwdiy/center.h"
class Listener;
typedef void (Listener::*Callback)();
extern "C" {
extern Callback gNoCallback;
void HideNote(CenterScene *), HideFooterButtons(CenterScene *),
    SetFooterButton(CenterScene *, int button, int enabled, int atOnce),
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
