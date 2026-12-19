/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowExchangeShelf ov005_021e5ddc_usa_Function
#define SetFooterButton target_0220185c
#define SetControlVisibility target_0200ea20
#define gCenterStepWatchPartnerAtShelf target_02206000
#define StartCenterFadeIn target_02202800
#define gNoCallback target_020bfc00
#define SetSignalShown target_02201bec
#define ShowHint target_021fc71c
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define SelectKindTab target_021fce78
#define OpenShelf target_021fcbf4
#define WatchLink target_021fff34
#define StartLinkStep target_021fc26c
#define SetBoardScreen target_021fa784
#define ShowCase target_02201e48
#define ShowCaseTurnButton target_02201cac
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern "C" SceneCallback gCenterStepWatchPartnerAtShelf;
#define kLeaveExchangeShelf gCenterSteps2[15]  /* 021e62a4 */
#define kAskSendOrRequest gCenterSteps2[14]  /* 021e6388 */
#define kStopExchange gCenterSteps2[13]  /* 021e61b4 */
#define kWatchPartnerAtShelf gCenterStepWatchPartnerAtShelf  /* 021e606c */
#pragma always_inline on

/* Page: the shelf of an exchange between two DS systems: the own products
 * ("Select a product to send that your partner doesn't already have.", the
 * button "Send") or the partner's catalog ("See anything interesting? Be
 * sure to request stuff you want.", "Request"). */
extern "C" void ShowExchangeShelf(CenterScene *scene, int show, int enter, int moving)
{
    if (moving != 0)
        return;
    if (show != 0) {
        SetSignalShown(scene, 1, 0);
        ShowHint(scene, GetMessageString(gMessageBank, scene->sending ? CENTER_MESSAGE(0x0d) : CENTER_MESSAGE(0x0e)), 0);
        SetFooterButton(scene, CENTER_BUTTON_OK, 0, enter);
        if (enter != 0) {
            SetFooterButton(scene, CENTER_BUTTON_BACK, 1, enter);
            SetFooterButton(scene, scene->sending ? CENTER_BUTTON_SEND : CENTER_BUTTON_REQUEST, 1, enter);
        }
        {
            scene->footerCallbacks[CENTER_BUTTON_BACK] = kLeaveExchangeShelf;
            SceneCallback ask = kAskSendOrRequest;
            int button = scene->sending ? CENTER_BUTTON_SEND : CENTER_BUTTON_REQUEST;
            scene->footerCallbacks[button] = ask;
        }
        scene->kindTab = SAVE_KIND_GAME;
        SelectKindTab(scene, scene->kindTab, 0, 0);
        if (scene->keepShelf == 0)
            OpenShelf(scene, 0, scene->sending, scene->kindTab, -1);
        scene->keepShelf = 0;
        scene->dimmed = 1;
        scene->brightness = 0;
        scene->root.flags &= ~SCENE_CONTROL_LOCKED;
        if (enter != 0) {
            SetControlVisibility(&scene->kindTabList, 1);
            StartCenterFadeIn(scene, gNoCallback);
        }
        WatchLink(scene, 1, 1, kStopExchange);
        StartLinkStep(scene, kWatchPartnerAtShelf);
    } else if (enter == 0) {
        SetBoardScreen(scene, 3);
        SetControlVisibility(&scene->shelf, 0);
        ShowCase(scene, 0, 1, 0);
        SetControlVisibility(&scene->titleSprites[0], 0);
        SetControlVisibility(&scene->kindTabList, 0);
        ShowCaseTurnButton(scene, 0, 1);
        SetFooterButton(scene, CENTER_BUTTON_SEND, 0, 1);
        SetFooterButton(scene, CENTER_BUTTON_REQUEST, 0, 1);
        StartCenterFadeIn(scene, gNoCallback);
    }
}
