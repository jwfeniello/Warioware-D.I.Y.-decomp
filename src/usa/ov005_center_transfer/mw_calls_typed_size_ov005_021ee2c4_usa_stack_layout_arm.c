/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReturnToCrateChoice ov005_021ee2c4_usa_stack_layout
#define ReplaceStep target_021fc664_a2444853730
#define ChangePageFromCrate target_021ee264_a3935904891
/* NAMES END */
#include "wwdiy/center.h"
extern SceneCallback gCenterSteps[];
extern SceneCallback gCenterStepReturnToCrateChoice_2;
extern int gCenterCrateOwner;

/* After an open crate was left, once the save manager is idle: back to the
 * choice between own and friends' crates, or to the list of friends. It
 * keeps itself as the step until then. */
void ReturnToCrateChoice(CenterScene *scene) {
    extern int ReplaceStep(CenterScene *, SceneCallback);
    extern void ChangePageFromCrate(CenterScene *, SceneCallback);
    SceneCallback page;

    if ((ReplaceStep(scene, gCenterStepReturnToCrateChoice_2) != 0) &&
        (scene->saveIdle != 0)) {
        if (gCenterCrateOwner == CENTER_CRATE_OWN) {
            page.function = gCenterSteps[CENTER_STEP_SHOW_CRATE_OWNER_PAGE_2].function;
            page.adjust = gCenterSteps[CENTER_STEP_SHOW_CRATE_OWNER_PAGE_2].adjust;
        } else {
            page.function = gCenterSteps[CENTER_STEP_SHOW_CRATE_FRIEND_PAGE].function;
            page.adjust = gCenterSteps[CENTER_STEP_SHOW_CRATE_FRIEND_PAGE].adjust;
        }
        ChangePageFromCrate(scene, page);
    }
}
