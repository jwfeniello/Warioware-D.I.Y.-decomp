#include "wwdiy/shop.h"
#include "wwdiy/save_access.h"

/* The scene's steps as the member functions that they are; its control base
 * (at 0x38) is what a control's step is called on. */
struct ShopSceneData { unsigned char data[0x38]; };
struct ShopSceneControl { int vtable; };
typedef void (ShopSceneControl::*ControlStep)();
struct ShopSteps : ShopSceneData, ShopSceneControl {
    void LoadRankedItemWhenIdle();
    void StopWhenItemLoaded();
    void WaitForItemLoad();
};
typedef void (ShopSteps::*ShopStepMethod)();

/* The callbacks of a ShopControl or a SceneList. */
struct SteppedControl {
    unsigned char before[0x5c];
    ControlStep step;
    unsigned char pad64[0xb4 - 0x64];
    ControlStep done;
    ControlStep GetStep() const { return step; }
};
#define STEPPED(list) ((SteppedControl *)&(list))

extern "C" {
extern int gShopSlot;
extern ControlStep gNoCallback;
void CancelPendingSaveOperation(SaveManager *);
void ShowButtonStateAndPlaySound(void *scene, void *button, unsigned char state, int animation, int soundOffset);
void SetSelectedEntryPanelCallback(ShopScene *, int);
void ChangeView(ShopScene *, int view, int);
}

/* CodeWarrior keeps the member-pointer literals of a source file in one table
 * (gShopSteps). This function's are entries 53 and 95 to 97 of it; the ones
 * it compares with have a definition here to get their place, and the arrays
 * stand for the literals of the file's other functions. */
#pragma always_inline on
static int sOtherLiterals1[53][2] = {1};
static int (*OtherLiterals1())[2] { return sOtherLiterals1; }
static ShopStepMethod sLoadingStep = &ShopSteps::WaitForItemLoad;
static int sOtherLiterals2[41][2] = {1};
static int (*OtherLiterals2())[2] { return sOtherLiterals2; }
static inline ShopStepMethod StopStep() { return &ShopSteps::StopWhenItemLoaded; }
static ShopStepMethod sRetryStep = &ShopSteps::LoadRankedItemWhenIdle;
static inline ShopStepMethod StopStepAfterCancel() { return &ShopSteps::StopWhenItemLoaded; }

#define SHOP_BOOTH_RANKING 3
#define ZOOM_2 (2 << 12)

/* The back button of the sales ranking: closes the item panel, goes back to
 * the fourth booth's view and stops the loading of the item under the
 * cursor. */
extern "C" void CloseSalesRanking(ShopScene *scene, MenuSprite *button) {
    gShopSlot = 0;
    ShowButtonStateAndPlaySound(scene, button, 0, 1, 0);
    SetSelectedEntryPanelCallback(scene, 0);
    ChangeView(scene, SHOP_BOOTH_RANKING, 0);
    scene->zoom = ZOOM_2;
    STEPPED(scene->entryList)->step = gNoCallback;
    STEPPED(scene->list6954)->step = gNoCallback;
    STEPPED(scene->list6954)->done = gNoCallback;
    if (STEPPED(scene->tabList)->GetStep() == (ControlStep)sLoadingStep) {
        CancelPendingSaveOperation(&gSaveManager);
        STEPPED(scene->tabList)->step = (ControlStep)StopStepAfterCancel();
    } else if (STEPPED(scene->tabList)->GetStep() == (ControlStep)sRetryStep) {
        STEPPED(scene->tabList)->step = (ControlStep)StopStep();
    }
}
