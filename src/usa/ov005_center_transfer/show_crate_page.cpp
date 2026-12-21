#include "wwdiy/center.h"
#include "wwdiy/center_exchange.h"
extern "C" {
extern SceneCallback gCenterSteps[];
extern int gCenterCrateKind, gCenterCrateSlot, gCenterCrateOwner;
extern CenterWork *gCenterWork;
extern u8 *gCenterCrateHeaders;
void SetSignalShown(CenterScene *, int, int),
    SetFooterButton(CenterScene *, int button, int enabled, int atOnce),
    SetSelectionMarkShape(CenterScene *, int), SetBoardScreen(CenterScene *, int),
    HideNote(CenterScene *), ShowCase(CenterScene *, int, int, int),
    MI_CpuCopy8(void *, void *, int), SetControlVisibility(void *, int),
    FocusCrateSlot(CenterScene *, void *), JumpObjectMotionToEnd(void *),
    target_021eda80(CenterScene *, int, int) /* DrawCrateItems */,
    SetSpriteAnimationIndex(void *, int), HideSelectionMarks(CenterScene *);
}

/* Page function: an open Storage Crate, the player's own or a friend's, with
 * two products each of games, records and comics. When the own crate is left
 * its headers go back to CenterWork. */
extern "C" void ShowCratePage(CenterScene *scene, int show, int first, int prepare) {
    if (prepare)
        return;
    if (show) {
        SetSignalShown(scene, 1, 1);
        scene->footerCallbacks[CENTER_BUTTON_BACK] = gCenterSteps[CENTER_STEP_PRESS_CRATE_BACK];
        SetFooterButton(scene, CENTER_BUTTON_BACK, 1, 0);
        SetSelectionMarkShape(scene, 4);
        if (first) {
            gCenterCrateKind = 0;
            gCenterCrateSlot = 0;
        }
        SetBoardScreen(scene, CENTER_LAYOUT_CRATES);
        HideNote(scene);
    } else if (!first) {
        SetSelectionMarkShape(scene, 3);
        ShowCase(scene, 0, 0, 0);
        if (!gCenterCrateOwner)
            MI_CpuCopy8(gCenterCrateHeaders, gCenterWork->ownHeaders, CENTER_CRATE_HEADERS_SIZE);
    }
    SetControlVisibility(&scene->boardList, !show && !first);
    if (show)
        FocusCrateSlot(
            scene, (u8 *)scene->cards + (gCenterCrateKind + CENTER_CARD_DOORS + gCenterCrateSlot * 3) *
                                            sizeof(MenuSprite));
    JumpObjectMotionToEnd(CENTER_ARRAY(scene, MenuSprite, footerButtons) + CENTER_BUTTON_SHIP);
    JumpObjectMotionToEnd(CENTER_ARRAY(scene, MenuSprite, footerButtons) + CENTER_BUTTON_RECEIVE);
    JumpObjectMotionToEnd(CENTER_ARRAY(scene, MenuSprite, footerButtons) + CENTER_BUTTON_DELETE);
    target_021eda80(scene, show, 1);
    MenuSprite *label = CENTER_ARRAY(scene, MenuSprite, cards) + CENTER_CARD_CRATE_OWNER;
    SetControlVisibility(label, show);
    SetSpriteAnimationIndex(label->image, gCenterCrateOwner == CENTER_CRATE_OWN ? 133 : 134);
    HideSelectionMarks(scene);
}
