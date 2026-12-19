/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowFriendHint ov005_021f84b0_usa_m2c_sweep_sp2p4_natural
#define UpdateOkFromKeyboard ov005_021f85fc_usa_m2c_sweep_sp2p4_byte
#define ShowHint target_021fc71c
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
/* NAMES END */
#include "wwdiy/center_exchange.h"

 ShowHint();
extern int gMessageBank;
extern int gCenterFriendRow;
extern int gCenterFriendPage;
extern CenterWork *gCenterWork;
int GetMessageString();

/* The hint for the selected entry of the friend roster: "You can edit or
 * delete friend names here." for a friend, "Select how you want to register
 * your friend from the buttons below." for an empty entry. */
void ShowFriendHint(CenterScene *scene) {
    int message;

    if (gCenterFriendRow < 0) {
        return;
    }
    if (CENTER_WIFI->friendUsed[gCenterFriendRow + (gCenterFriendPage * 5)] != 0) {
        message = CENTER_MESSAGE(0x12);
    } else {
        message = CENTER_MESSAGE(0x15);
    }
    ShowHint(scene, GetMessageString(&gMessageBank, message), 0);
}

/* Step of the footer's OK button on the typing pages: it comes and goes with
 * the keyboard's own OK button. */
void UpdateOkFromKeyboard(CenterScene *scene) {
    MenuSprite *buttons = scene->footerButtons;

    buttons[CENTER_BUTTON_OK].motionFlags = (unsigned char) ((buttons[CENTER_BUTTON_OK].motionFlags & ~CENTER_MOTION_FORWARD) | (((unsigned int) (scene->keyboard->okButton.motionFlags << 0x1F) >> 0x1F) & 1));
}
