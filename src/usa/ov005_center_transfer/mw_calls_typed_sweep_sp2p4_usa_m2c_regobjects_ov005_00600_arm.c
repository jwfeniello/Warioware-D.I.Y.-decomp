/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CloseWindowAfterDelay ov005_021fc480_usa_m2c_regobjects_sweep_sp2p4_registers_open
#define CancelPromptWindow target_020387d4
#define gNoCallback target_020bfc00
#define CanRunStep target_021fc1d8
#define SetCenterStep target_021fc004_a1051944562
/* NAMES END */
#include "wwdiy/center_exchange.h"
void CancelPromptWindow();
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
