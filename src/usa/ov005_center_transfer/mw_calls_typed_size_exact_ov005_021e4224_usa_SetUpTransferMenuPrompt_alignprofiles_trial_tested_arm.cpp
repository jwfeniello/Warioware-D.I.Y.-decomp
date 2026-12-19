/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GoForwardInNotice ov005_021e4224_usa_SetUpTransferMenuPrompt_v0
#define gSaveManager target_021a2d24
#define gSaveRecord2000 target_021a4d24
#define gCenterStepCloseWirelessNotice target_02206188
#define SetFooterButton target_0220185c
#define StartMotionDelay target_0200f274
#define StartCenterFadeOut target_0220276c
#define SetCenterStep target_021fc004
#define gNoCallback target_020bfc00
/* NAMES END */
/* The scene as its C++ classes: the control is its second base, and the
 * cast of a callback to it lowers the `this` adjustment. */
struct MenuBase {
    unsigned char base[56];
};
struct Control {
    int entry;
};
struct Scene : MenuBase, Control {};
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern "C" SceneCallback gCenterStepCloseWirelessNotice;
#define kShowNextNoticePage gCenterSteps2[62]  /* 021e4348 */
#define kCloseWirelessNotice gCenterStepCloseWirelessNotice  /* 021e44b0 */
typedef void (Scene::*Action)();
typedef void (Control::*Callback)();
extern "C" {
extern unsigned char gSaveRecord2000[], gSaveManager[];
}
#define SAVE_NOTICE_READ 0xb1f             /* in gSaveRecord2000: 2 once the notice was read */
#define SAVE_DIRTY 0x28b08                 /* in gSaveManager */

/* "Next" and "OK" in the notice: turns to the second page after 8 frames;
 * on the second page marks the notice as read and closes it. */
extern "C" void GoForwardInNotice(CenterScene *scene) {
    if (scene->noticePage < CENTER_NOTICE_LAST_PAGE) {
        SetFooterButton(scene, CENTER_BUTTON_LEAVE, 0, 0);
        SetFooterButton(scene, CENTER_BUTTON_BACK, 0, 0);
        scene->root.receiver = (unsigned char *)(Control *)(Scene *)scene;
        StartMotionDelay(&scene->root, 8);
        *(Callback *)&scene->root.done = static_cast<Callback>(*(Action *)&kShowNextNoticePage);
        scene->root.flags |= SCENE_CONTROL_LOCKED;
    } else {
        unsigned char *save = gSaveManager;
        if (gSaveRecord2000[SAVE_NOTICE_READ] != 2) {
            save[0x2b1f] = 2;                  /* the same byte, reached from gSaveManager */
            save[SAVE_DIRTY] = 1;
        }
        StartCenterFadeOut(scene, kCloseWirelessNotice, 1, 0, 1);
        SetCenterStep(scene, 0, gNoCallback);
        scene->noticeList.motion[8] &= ~1;     /* slides the board on the top screen out */
    }
}
