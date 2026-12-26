#include "wwdiy/center_exchange.h"

/* Entries of the callback table, by number. */
#define gStep73StartLeaveShelf PressShelfBack_data_022051e8
#define gStep283FinishShelfThenRunSecond FadeOutThenRunSecond_data_02205878
extern SceneCallback gNoCallback;
extern SceneCallback gStep73StartLeaveShelf;
extern SceneCallback gStep283FinishShelfThenRunSecond;
void ShowCase(CenterScene *, int show, int atOnce, unsigned source);

/* Back on the shelf page: slides the case away and fades out - the touch
 * screen, and the top screen too while a delivery is shown on it - before the
 * page's onShelfBack runs. `atOnce` is not used. */
void PressShelfBack(CenterScene *scene, int atOnce) {
    extern void SetCenterStep();
    extern void StartCenterFadeOut();
    int touchScreen;
    int topScreen;

    ShowCase(scene, 0, 0, 0U);
    topScreen = (int) scene->deliveryShown;
    touchScreen = 1;
    StartCenterFadeOut(scene, gStep73StartLeaveShelf, 1U, topScreen, touchScreen);
    SetCenterStep(scene, 0, gNoCallback);
}

/* Fades both screens out; then onPicked2 runs. */
void FadeOutThenRunSecond(CenterScene *scene) {
    extern void SetCenterStep();
    extern void StartCenterFadeOut();
    int touchScreen;
    int topScreen;

    topScreen = 1;
    touchScreen = 1;
    StartCenterFadeOut(scene, gStep283FinishShelfThenRunSecond, 1U, topScreen, touchScreen);
    SetCenterStep(scene, 0, gNoCallback);
}
