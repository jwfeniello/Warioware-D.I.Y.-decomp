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
