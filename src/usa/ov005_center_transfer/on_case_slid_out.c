#include "wwdiy/center_exchange.h"
extern SceneCallback gNoCallback;
void SetControlVisibility(void *, int);

/* The case has slid out: hides it. */
void OnCaseSlidOut(CenterScene *scene) {
    SetControlVisibility(&scene->packageCase, 0);
    scene->packageCase.onScroll = gNoCallback;
}
