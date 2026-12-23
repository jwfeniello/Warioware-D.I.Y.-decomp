#include "wwdiy/center.h"
#include "wwdiy/center_exchange.h"
extern "C" {
extern u8 gMessageBank[];
int GetMessageString(void *, int);
void SetSignalShown(CenterScene *, int, int),
    SetFooterButton(CenterScene *, int button, int enabled, int atOnce),
    SetSelectionMarkShape(CenterScene *, int), SetBoardScreen(CenterScene *, int),
    SetControlVisibility(void *, int), DrawBoardHeading(CenterScene *);
}

/* The page's routines as the member functions of the scene that they are; its
 * control base (at 0x38) is what the callbacks are called on. */
struct CenterBase {
    unsigned char data[0x38];
};
struct CenterControl {
    int entry;
};
typedef void (CenterControl::*ControlStep)();
struct CenterSteps : CenterBase, CenterControl {
    void OpenFriendCrate();
    void ShowCrateOwnerPage();
    void PressCrateFriend();
    void PressCrateFriendBack();
    void UpdateCrateFriendPage();
    void PressCrateFriendTab();
};
typedef void (CenterSteps::*PageStep)();

/* CenterScene.nextPage. */
struct CenterNextPage {
    PageStep page;
    PageStep GetPage() const { return page; }
};

/* CodeWarrior keeps the member-pointer literals of a source file in one table
 * (gCenterSteps), and this page's are not next to each other in it. Each has
 * a function here; the arrays stand for the other functions' literals. */
#pragma always_inline on
static int sOtherLiterals1[126][2] = {1};
static int (*OtherLiterals1())[2] { return sOtherLiterals1; }
static inline PageStep OpenFriendCrateStep() { return &CenterSteps::OpenFriendCrate; }
static int sOtherLiterals2[199][2] = {1};
static int (*OtherLiterals2())[2] { return sOtherLiterals2; }
static inline bool LeavesCrates(CenterScene *scene) {
    return ((CenterNextPage *)&scene->nextPage)->GetPage() != &CenterSteps::ShowCrateOwnerPage;
}
static inline PageStep PressCrateFriendStep() { return &CenterSteps::PressCrateFriend; }
static int sOtherLiterals3[2][2] = {1};
static int (*OtherLiterals3())[2] { return sOtherLiterals3; }
static inline PageStep PressCrateFriendBackStep() { return &CenterSteps::PressCrateFriendBack; }
static inline PageStep UpdateCrateFriendPageStep() { return &CenterSteps::UpdateCrateFriendPage; }
static int sOtherLiterals4[283][2] = {1};
static int (*OtherLiterals4())[2] { return sOtherLiterals4; }
static inline PageStep PressCrateFriendTabStep() { return &CenterSteps::PressCrateFriendTab; }
#define FOOTER_STEP(scene, button) (*(PageStep *)&(scene)->footerCallbacks[button])

extern "C" {
extern int gCenterFriendPage, gCenterFriendRow;
void SetCenterStep(CenterScene *, int, ControlStep), ShowHint(CenterScene *, int text, int),
    LayOutFriendList(CenterScene *, ControlStep pressTab, ControlStep pressRow, int),
    UnselectFriendPages(CenterScene *), UnselectFriendRows(CenterScene *),
    FinishSpriteImageAnimation(void *), PressCrateFriend(CenterScene *, void *),
    ShowCrateOwnerPage(CenterScene *, int, int, int);
int SelectFriendPage(CenterScene *, void *tab, int);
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
        SetCenterStep(scene, 1, (ControlStep)UpdateCrateFriendPageStep());
        ShowHint(scene, GetMessageString(gMessageBank, CENTER_MESSAGE(0x07)), 0);
        FOOTER_STEP(scene, CENTER_BUTTON_BACK) = PressCrateFriendBackStep();
        SetFooterButton(scene, CENTER_BUTTON_BACK, 1, 0);
        FOOTER_STEP(scene, CENTER_BUTTON_OK) = OpenFriendCrateStep();
        SetFooterButton(scene, CENTER_BUTTON_OK, 1, 0);
        SetSelectionMarkShape(scene, 5);
        if (first) {
            gCenterFriendPage = -1;
            gCenterFriendRow = -1;
        }
        SetBoardScreen(scene, CENTER_LAYOUT_PAPER2);
        LayOutFriendList(scene, (ControlStep)PressCrateFriendTabStep(), (ControlStep)PressCrateFriendStep(), 0);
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
        if (LeavesCrates(scene)) {
            ShowCrateOwnerPage(scene, 1, 0, 0);
            ShowCrateOwnerPage(scene, 0, 0, 0);
        }
    }
}
