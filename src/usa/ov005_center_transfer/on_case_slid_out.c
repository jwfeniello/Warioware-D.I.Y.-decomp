#include "wwdiy/center_exchange.h"
#include "wwdiy/decls/main_graphics.h"
extern SceneCallback gNoCallback;

/* The case has slid out: hides it. */
void OnCaseSlidOut(CenterScene *scene) {
    SetControlVisibility(&scene->packageCase, 0);
    scene->packageCase.onScroll = gNoCallback;
}
