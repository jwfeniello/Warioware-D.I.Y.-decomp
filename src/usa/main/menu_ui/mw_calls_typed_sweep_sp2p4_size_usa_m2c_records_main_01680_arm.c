/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CountDownIdleTimer main_02039d1c_usa_m2c_records_sweep_sp2p4_natural_s
/* NAMES END */
#include "wwdiy/menu_ui.h"

/* Counts the scene's idle time down by a frame; 0 when it has run out. */
int CountDownIdleTimer(SceneBase *scene) {
    unsigned int frames;

    frames = scene->editorIdleTimer;
    if ((int)frames > 0) {
        scene->editorIdleTimer = frames - 1;
        return 1;
    }
    return 0;
}
