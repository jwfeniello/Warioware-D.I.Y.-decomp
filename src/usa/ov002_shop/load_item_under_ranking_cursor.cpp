#include "wwdiy/shop.h"
#include "wwdiy/save_access.h"

extern "C" {
extern int gShopSlot;
void CancelPendingSaveOperation(SaveManager *);
void LoadRankedItem(ShopScene *, ShopControl *);
}

/* The scene's steps as the member functions that they are; its control base
 * (at 0x38) is what a control's step is called on. */
struct ShopSceneData { unsigned char data[0x38]; };
struct ShopSceneControl { int vtable; };
typedef void (ShopSceneControl::*ControlStep)();
struct ShopSteps : ShopSceneData, ShopSceneControl {
    void LoadItemUnderCursor();
    void LoadRankedItemWhenIdle();
    void WaitForItemLoad();
};
typedef void (ShopSteps::*ShopStepMethod)();

/* ShopControl.step. */
struct SteppedControl {
    unsigned char before[0x5c];
    ControlStep step;
    ControlStep GetStep() const { return step; }
    bool IsIdle() const { return !GetStep(); }
};

/* CodeWarrior keeps the member-pointer literals of a source file in one table
 * (gShopSteps). This function's are entries 78, 79 and 181 of it; the first
 * two have a definition here to get that place, and the arrays stand for the
 * literals of the file's other functions. */
#pragma always_inline on
static int sOtherLiterals1[78][2] = {1};
static int (*OtherLiterals1())[2] { return sOtherLiterals1; }
static ShopStepMethod sLoadStep = &ShopSteps::LoadItemUnderCursor;
static inline ShopStepMethod RetryStep() { return &ShopSteps::LoadRankedItemWhenIdle; }
static int sOtherLiterals2[101][2] = {1};
static int (*OtherLiterals2())[2] { return sOtherLiterals2; }

/* Step of the ranking: loads the item under the cursor, or when a load
 * runs, cancels it first and starts again once it has stopped. */
extern "C" void LoadItemUnderRankingCursor(ShopScene *scene, SteppedControl *control) {
    if (gShopSlot == -1)
        return;
    if (control->GetStep() == (ControlStep)&ShopSteps::WaitForItemLoad) {
        CancelPendingSaveOperation(&gSaveManager);
        control->step = (ControlStep)RetryStep();
    } else {
        bool canLoad = control->GetStep() == (ControlStep)sLoadStep || control->IsIdle();
        if (canLoad)
            LoadRankedItem(scene, (ShopControl *)control);
    }
}
