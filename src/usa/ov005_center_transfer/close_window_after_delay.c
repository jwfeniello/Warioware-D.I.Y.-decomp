#include "wwdiy/center_exchange.h"
#include "wwdiy/decls/main_menu_ui.h"
extern SceneCallback gNoCallback;
int CanRunStep();

/* Step that closes a window after a second. */
void CloseWindowAfterDelay(CenterScene *scene) {
    extern void SetCenterStep();
    if (CanRunStep() == 0) {
        return;
    }
    if (scene->timer < CENTER_WINDOW_FRAMES) {
        return;
    }
    CancelPromptWindow(scene);
    SetCenterStep(scene, 0, gNoCallback);
}
