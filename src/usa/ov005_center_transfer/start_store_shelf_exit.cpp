#include "wwdiy/center.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/main_system.h"
#include "wwdiy/decls/ov005_center_transfer.h"
extern "C" {
extern SceneCallback gCenterSteps[];
void ShowPromptPlain(CenterScene *, void *window, SceneCallback done);
}

/* Leaves the store's shelves: "Please wait!" (0x07007e) until the running
 * download is put away, then LeaveStoreShelf. */
extern "C" void StartStoreShelfExit(CenterScene *scene) {
    MenuSprite *window = (IsInStore(scene) ? &scene->movingBoxB : &scene->movingBox);
    ShowWindowText(scene, GetMessageString(gMessageBank, CENTER_MESSAGE(0x7E)), window,
                           &scene->baseWindow1);
    SceneCallback done = gCenterSteps[CENTER_STEP_LEAVE_STORE_SHELF];
    done.adjust -= SCENE_CALLBACK_ADJUST;
    SceneCallback *pending = &done;
    ShowPromptPlain(scene, (IsInStore(scene) ? &scene->movingBoxB : &scene->movingBox),
                    *pending);
    PlaySoundEffect(scene->soundA, 38);
    SceneCallback step = gCenterSteps[CENTER_STEP_WAIT_FOR_STORE_SHELF_EXIT];
    step.adjust -= SCENE_CALLBACK_ADJUST;
    SetCenterStep(scene, 1, step);
    scene->timer = 0;
}
