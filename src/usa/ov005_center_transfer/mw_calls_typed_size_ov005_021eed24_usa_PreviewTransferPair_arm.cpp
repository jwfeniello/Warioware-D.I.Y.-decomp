/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowCrateShipShelf ov005_021eed24_usa_PreviewTransferPair
#define gNoCallback target_020bfc00
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define GetOpenCrateSlot target_021ed528
#define ShowHint target_021fc71c
#define RunShelfPage target_021f9d50
/* NAMES END */
#include "wwdiy/center.h"
extern "C" {
extern SceneCallback gNoCallback, gCenterSteps[], gCenterSteps2[];
extern int gCenterCrateKind;
extern u8 *gCenterCrateHeaders, gMessageBank[];
int GetMessageString(void *, int);
CenterCrateSlot *GetOpenCrateSlot(CenterScene *, int, int);
void ShowHint(CenterScene *, int text, int),
    RunShelfPage(CenterScene *, int picking, int show, int first, int prepare,
                                       SceneCallback back, SceneCallback, SceneCallback toMenu,
                                       SceneCallback toOwnerPage, SceneCallback ok);
}

/* Page function: the player's shelf, to choose the product to ship to a
 * crate ("What do you want to ship? Select it, then tap OK!", 0x070009).
 * While the shelf is set up, 0x39FA8 points to the header of the product of
 * this kind that is in the crate already, so that it can be left out,
 * probably. */
extern "C" void ShowCrateShipShelf(CenterScene *scene, int show, int first, int prepare) {
    *(u8 **)&scene->shelfExtraHeader = 0;
    for (int i = 0; i < CENTER_CRATE_SLOTS; i++) {
        if (GetOpenCrateSlot(scene, gCenterCrateKind, i)->filled) {
            int kind = *(volatile int *)&gCenterCrateKind;
            u8 *headers = gCenterCrateHeaders;
            *(u8 **)&scene->shelfExtraHeader = headers + kind * 512 + i * SAVE_HEADER_SIZE;
            break;
        }
    }
    RunShelfPage(scene, 1, show, first, prepare,
                                       gCenterSteps[CENTER_STEP_RETURN_TO_CRATE_FROM_SHELF], gNoCallback,
                                       gCenterSteps[CENTER_STEP_SHOW_WFC_MENU_AFTER_CRATE_SHELF],
                                       gCenterSteps2[CENTER_STEP_RETURN_TO_CRATE_OWNER_FROM_SHELF - 512],
                                       gCenterSteps2[CENTER_STEP_PRESS_SHIP_TO_CRATE - 512]);
    *(u8 **)&scene->shelfExtraHeader = 0;
    ShowHint(scene, GetMessageString(gMessageBank, CENTER_MESSAGE(0x09)), 0);
}
