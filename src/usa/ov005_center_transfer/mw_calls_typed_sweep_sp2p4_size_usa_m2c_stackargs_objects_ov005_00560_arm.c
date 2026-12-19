/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RunWirelessRegisterPage ov005_021f9440_usa_m2c_stackargs_objects_sweep_sp2p4_both_s
#define SetBoardScreen target_021fa784
#define OpenPartnerSearch target_021fd338
#define SetFooterButton target_0220185c
#define SetControlVisibility target_0200ea20
#define SaveFriendRoster target_021f8284
#define CloseLink target_021ff514
/* NAMES END */
#include "wwdiy/center_exchange.h"
extern SceneCallback gCenterSteps[];
void SetControlVisibility();
void SaveFriendRoster();
void SetBoardScreen();
void OpenPartnerSearch();
void CloseLink();
void SetFooterButton();

/* Page: registering a friend wirelessly. It is a partner search
 * (OpenPartnerSearch) with these texts: "Select who to connect with.", "Be the
 * Host", "Register {0} to your friend roster?", refused by the partner "{0}
 * rejected your friend roster registration. Sorry.", refused here "You did
 * not register {0} to your friend roster.", and "Registering to friend
 * roster... Please wait." while both exchange their friend records. */
void RunWirelessRegisterPage(CenterScene *scene, int show, int first, int prepare) {
    /* The unused copies make room for the stack arguments as retail does. */
    int outgoing_24;
    int outgoing_20;
    int outgoing_1c;
    int outgoing_18;
    int outgoing_14;
    int outgoing_10;
    unsigned char outgoing_c;
    int outgoing_8;
    int outgoing_4;
    int outgoing_0;

    if (prepare == 0) {
        if (show != 0) {
            scene->footerCallbacks[CENTER_BUTTON_BACK] = gCenterSteps[328] /* BackFromWirelessRegister */;
            SetFooterButton(scene, CENTER_BUTTON_BACK, 1, 0);
            scene->footerCallbacks[CENTER_BUTTON_OK] = gCenterSteps[23] /* PressPartnerOk */;
            SetFooterButton(scene, CENTER_BUTTON_OK, 1, 0);
            outgoing_0 = CENTER_MESSAGE(0x78);
            outgoing_4 = CENTER_MESSAGE(0x77);
            outgoing_8 = CENTER_MESSAGE(0x75);
            outgoing_c = 0;
            outgoing_10 = gCenterSteps[123].function;
            outgoing_14 = gCenterSteps[123].adjust;
            outgoing_18 = gCenterSteps[24].function;
            outgoing_1c = gCenterSteps[24].adjust;
            outgoing_20 = gCenterSteps[319].function;
            outgoing_24 = gCenterSteps[319].adjust;
            OpenPartnerSearch(scene, CENTER_MESSAGE(0x16), CENTER_MESSAGE(0xa4), CENTER_MESSAGE(0x71), outgoing_0, outgoing_4, outgoing_8, outgoing_c, gCenterSteps[123] /* StartFriendExchange */, gCenterSteps[24] /* RegisterPartner */, gCenterSteps[319] /* LeaveWirelessRegister */);
            if (first != 0) {
                SetBoardScreen(scene, CENTER_LAYOUT_PAPER0);
                SaveFriendRoster(scene);
            }
        } else if (first == 0) {
            SetBoardScreen(scene, CENTER_LAYOUT_PAPER3);
            if (scene->link->connected != 0) {
                CloseLink(scene, 0);
            }
        }
        SetControlVisibility(&scene->friendChoiceList, show);
    }
}
