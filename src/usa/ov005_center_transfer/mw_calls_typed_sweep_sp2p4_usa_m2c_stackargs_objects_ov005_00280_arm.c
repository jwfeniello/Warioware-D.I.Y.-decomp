/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectOwnCratesCard ov005_021ebad8_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define SelectFriendCratesCard ov005_021ebb3c_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define HighlightCrateOwnerCard ov005_021ebd38_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define SelectControl target_02201b00
#define ShowHint target_021fc71c
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define gCenterStepResetCrateOwnerCards target_02205a70
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern SceneCallback gCenterStepResetCrateOwnerCards;
#define kResetCrateOwnerCards gCenterStepResetCrateOwnerCards  /* 021ebcf4 */
extern int gCenterCrateOwner;

/* The cards of the Warehouse's menu (gCenterCrateOwner): "These are your
 * Crates. Do you want to store some products?" and "These are your friends'
 * Crates. Wanna take a peek inside?" */

void SelectOwnCratesCard(CenterScene *scene, MenuSprite *card) {
    int message;

    gCenterCrateOwner = CENTER_CRATE_OWN;
    SelectControl(scene, card, kResetCrateOwnerCards);
    if (gCenterCrateOwner == CENTER_CRATE_OWN) {
        message = CENTER_MESSAGE(0x02);
    } else {
        message = CENTER_MESSAGE(0x03);
    }
    ShowHint(scene, GetMessageString(gMessageBank, message), 0);
}

/* The card "Friends' Crates" was touched. */
void SelectFriendCratesCard(CenterScene *scene, MenuSprite *card) {
    int message;

    gCenterCrateOwner = CENTER_CRATE_FRIEND;
    SelectControl(scene, card, kResetCrateOwnerCards);
    if (gCenterCrateOwner == CENTER_CRATE_OWN) {
        message = CENTER_MESSAGE(0x02);
    } else {
        message = CENTER_MESSAGE(0x03);
    }
    ShowHint(scene, GetMessageString(gMessageBank, message), 0);
}

/* The same for the card chosen already, when the page opens. */
void HighlightCrateOwnerCard(CenterScene *scene, MenuSprite *card) {
    int message;

    SelectControl(scene, card, kResetCrateOwnerCards);
    if (gCenterCrateOwner == CENTER_CRATE_OWN) {
        message = CENTER_MESSAGE(0x02);
    } else {
        message = CENTER_MESSAGE(0x03);
    }
    ShowHint(scene, GetMessageString(gMessageBank, message), 0);
}
