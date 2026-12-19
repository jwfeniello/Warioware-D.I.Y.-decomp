/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateCrateButtons ov005_021ed7dc_usa_UpdateTransferSlotActions
#define SetFooterButton target_0220185c
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define GetOpenCrateSlot target_021ed528
#define ShowHint target_021fc71c
#define IsInCatalog target_02202ae0
#define SetMessageArg target_0200c250
#define ExpandTextMarkers target_0200c084
/* NAMES END */
#include "wwdiy/center.h"
extern "C" {
extern SceneCallback gCenterSteps[], gCenterSteps2[];
extern int gCenterCrateKind, gCenterCrateSlot, gCenterCrateOwner, gCenterFriendRow, gCenterFriendPage;
extern CenterWork *gCenterWork;
extern u8 *gCenterCrateHeaders, gMessageBank[];
int GetMessageString(void *, int);
CenterCrateSlot *GetOpenCrateSlot(CenterScene *, int, int);
int IsInCatalog(CenterScene *, int kind, u8 *header, int *);
void SetFooterButton(CenterScene *, int button, int enabled, int atOnce),
    SetMessageArg(void *, int, void *), ExpandTextMarkers(void *, int),
    ShowHint(CenterScene *, int text, int);
}

/* Sets up the buttons of the open crate for the selected slot: "Ship" on an
 * empty slot of the own crate, "Delete" on a product there, "Receive" on any
 * product the player does not have yet. Also picks the text at the bottom:
 * "This is what's in storage. What are you going to do now?" (0x070005),
 * "There's nothing in here yet..." (4), "Select a product to receive..."
 * (6) or "It seems that {0} hasn't stored anything." (8). */
extern "C" void UpdateCrateButtons(CenterScene *scene) {
    int filled = GetOpenCrateSlot(scene, gCenterCrateKind, gCenterCrateSlot)->filled != 0;
    if (filled) {
        SetFooterButton(scene, CENTER_BUTTON_SHIP, 0, 0);
        if (!gCenterCrateOwner) {
            scene->footerCallbacks[CENTER_BUTTON_DELETE] = gCenterSteps[CENTER_STEP_PRESS_CRATE_DELETE];
            SetFooterButton(scene, CENTER_BUTTON_DELETE, 1, 0);
        }
        if (IsInCatalog(scene, gCenterCrateKind,
                                   gCenterCrateHeaders + gCenterCrateKind * 512 + gCenterCrateSlot * 256,
                                   0)) {
            SetFooterButton(scene, CENTER_BUTTON_RECEIVE, 0, 0);
        } else {
            scene->footerCallbacks[CENTER_BUTTON_RECEIVE] =
                gCenterSteps2[CENTER_STEP_PRESS_CRATE_SHIP_OR_RECEIVE_2 - 512];
            SetFooterButton(scene, CENTER_BUTTON_RECEIVE, 1, 0);
        }
    } else {
        if (!gCenterCrateOwner) {
            scene->footerCallbacks[CENTER_BUTTON_SHIP] =
                gCenterSteps[CENTER_STEP_PRESS_CRATE_SHIP_OR_RECEIVE];
            SetFooterButton(scene, CENTER_BUTTON_SHIP, 1, 0);
        }
        SetFooterButton(scene, CENTER_BUTTON_RECEIVE, 0, 0);
        SetFooterButton(scene, CENTER_BUTTON_DELETE, 0, 0);
    }
    int message;
    if (!gCenterCrateOwner)
        message = filled ? CENTER_MESSAGE(0x05) : CENTER_MESSAGE(0x04);
    else {
        message = CENTER_MESSAGE(0x08);
        for (int kind = 0; kind < CENTER_CRATE_KINDS; kind++) {
            for (int slot = 0; slot < CENTER_CRATE_SLOTS; slot++) {
                if (GetOpenCrateSlot(scene, kind, slot)->filled) {
                    message = CENTER_MESSAGE(0x06);
                    break;
                }
            }
        }
        if (message == CENTER_MESSAGE(0x08)) {
            int who = gCenterFriendRow + CENTER_FRIEND_PAGE * gCenterFriendPage;
            SetMessageArg(&scene->textBuffer, 0, gCenterWork->friendNames[who]);
            ExpandTextMarkers(&scene->textBuffer, GetMessageString(gMessageBank, message));
            ShowHint(scene, (int)scene->textBuffer.text, 0);
            return;
        }
    }
    ShowHint(scene, GetMessageString(gMessageBank, message), 0);
}
