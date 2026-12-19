/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowCrateFriendPage ov005_021ec8f8_usa_SetTransferSlotPanelVisibility_v0
#define SetFooterButton target_0220185c
#define SetControlVisibility target_0200ea20
#define ShowCrateOwnerPage target_021eb764
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define SetSignalShown target_02201bec
#define SetSelectionMarkShape target_022025a8
#define SetBoardScreen target_021fa784
#define DrawBoardHeading target_021fb9c4
#define SetCenterStep target_021fc004
#define ShowHint target_021fc71c
#define LayOutFriendList target_021febdc
#define UnselectFriendPages target_021fecd8
#define UnselectFriendRows target_021fed1c
#define FinishSpriteImageAnimation target_0200ac00
#define PressCrateFriend target_021eccdc
#define SelectFriendPage target_021ff318
/* NAMES END */
#include "wwdiy/center.h"
#include "wwdiy/center_exchange.h"
extern "C" {
extern SceneCallback gCenterSteps[], gCenterSteps2[];
extern u8 gMessageBank[];
int GetMessageString(void *, int);
void SetSignalShown(CenterScene *, int, int),
    SetFooterButton(CenterScene *, int button, int enabled, int atOnce),
    SetSelectionMarkShape(CenterScene *, int), SetBoardScreen(CenterScene *, int),
    SetControlVisibility(void *, int), DrawBoardHeading(CenterScene *),
    SetCenterStep(CenterScene *, int, SceneCallback);
}

struct Receiver {};

typedef void (Receiver::*Callback)();
extern "C" {
extern Callback gCenterStepShowCrateOwnerPage_3;
extern int gCenterFriendPage, gCenterFriendRow;
void ShowHint(CenterScene *, int text, int),
    LayOutFriendList(CenterScene *, SceneCallback pressTab, SceneCallback pressRow, int),
    UnselectFriendPages(CenterScene *), UnselectFriendRows(CenterScene *),
    FinishSpriteImageAnimation(void *), PressCrateFriend(CenterScene *, void *),
    ShowCrateOwnerPage(CenterScene *, int, int, int);
int SelectFriendPage(CenterScene *, void *tab, int);
}

/* CenterScene.nextPage as a pointer to member, to compare with a step. */
static inline Callback nextPage(CenterScene *scene) {
    return *(Callback *)&scene->nextPage;
}

/* Page function: the friends whose crates can be opened, in pages of five,
 * with marks for what is in each crate ("Whose Crates do you want to look
 * in? Reference the marks on the right.", 0x070007). `first` is set when the
 * page is entered from the choice before it: no friend is chosen then. */
extern "C" void ShowCrateFriendPage(CenterScene *scene, int show,
                                                                     int first, int prepare) {
    if (prepare)
        return;
    if (show) {
        scene->heading = 6;
        DrawBoardHeading(scene);
        SetSignalShown(scene, 1, 1);
        SceneCallback step = gCenterSteps[CENTER_STEP_UPDATE_CRATE_FRIEND_PAGE];
        step.adjust -= SCENE_CALLBACK_ADJUST;
        SetCenterStep(scene, 1, step);
        ShowHint(scene, GetMessageString(gMessageBank, CENTER_MESSAGE(0x07)), 0);
        scene->footerCallbacks[CENTER_BUTTON_BACK] = gCenterSteps[CENTER_STEP_PRESS_CRATE_FRIEND_BACK];
        SetFooterButton(scene, CENTER_BUTTON_BACK, 1, 0);
        scene->footerCallbacks[CENTER_BUTTON_OK] = gCenterSteps[CENTER_STEP_OPEN_FRIEND_CRATE];
        SetFooterButton(scene, CENTER_BUTTON_OK, 1, 0);
        SetSelectionMarkShape(scene, 5);
        if (first) {
            gCenterFriendPage = -1;
            gCenterFriendRow = -1;
        }
        SetBoardScreen(scene, CENTER_LAYOUT_PAPER2);
        SceneCallback pressTab, pressRow;
        pressRow = gCenterSteps[CENTER_STEP_PRESS_CRATE_FRIEND];
        pressRow.adjust -= SCENE_CALLBACK_ADJUST;
        pressTab = gCenterSteps2[CENTER_STEP_PRESS_CRATE_FRIEND_TAB - 512];
        pressTab.adjust -= SCENE_CALLBACK_ADJUST;
        LayOutFriendList(scene, pressTab, pressRow, 0);
    }
    SetControlVisibility(&scene->friendList, show);
    SetControlVisibility(&scene->friendPageList, show);
    UnselectFriendPages(scene);
    UnselectFriendRows(scene);
    if (show) {
        int page = gCenterFriendPage;
        int row = gCenterFriendRow;
        gCenterFriendRow = -1;
        gCenterFriendPage = -1;
        if (page < 0)
            page = 0;
        u8 *tab = (u8 *)scene->friendPageTabs + page * sizeof(MenuSprite);
        if (SelectFriendPage(scene, tab, 0))
            SetFooterButton(scene, CENTER_BUTTON_OK, gCenterFriendRow >= 0, 0);
        FinishSpriteImageAnimation(tab + 0xc8);
        if (!first && row >= 0 && gCenterFriendRow != row)
            PressCrateFriend(scene, (u8 *)scene->friendRows + row * sizeof(MenuSprite));
    }
    if (!show && !first) {
        if (nextPage(scene) != gCenterStepShowCrateOwnerPage_3) {
            ShowCrateOwnerPage(scene, 1, 0, 0);
            ShowCrateOwnerPage(scene, 0, 0, 0);
        }
    }
}
