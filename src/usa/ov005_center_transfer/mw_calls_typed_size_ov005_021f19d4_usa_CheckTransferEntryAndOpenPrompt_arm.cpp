/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateChallengePage ov005_021f19d4_usa_CheckTransferEntryAndOpenPrompt
#define gNoCallback target_020bfc00
#define CanRunStep target_021fc1d8
#define GetChallengeText target_021f0910
#define IsWindowClosed target_02202b90
#define ShowWifiErrorWhenClosed target_022005a0
#define GetChallengeTimeLeft target_021efc98
#define DrawChallengeTimeLeft target_021f0680
#define SetFooterButton target_0220185c
/* NAMES END */
#include "wwdiy/center.h"
class Listener;
typedef void (Listener::*Callback)();
extern "C" {
extern Callback gNoCallback, gCenterStepLeaveChallengeOffline;
int CanRunStep(CenterScene *), GetChallengeText(CenterScene *),
    IsWindowClosed(CenterScene *),
    ShowWifiErrorWhenClosed(CenterScene *, Callback offline, Callback retry);
void GetChallengeTimeLeft(CenterScene *, int *days, int *hours, int *minutes, int text),
    DrawChallengeTimeLeft(CenterScene *, int text),
    SetFooterButton(CenterScene *, int button, int enabled, int atOnce);
}

/* Step of the challenge's page: keeps the time left up to date, turns
 * "Enter" off when it runs out, and watches the connection. */
extern "C" void UpdateChallengePage(CenterScene *scene) {
    if (!CanRunStep(scene))
        return;
    int text = GetChallengeText(scene);
    if (text) {
        int days = 0, hours = 0, minutes = 0;
        GetChallengeTimeLeft(scene, &days, &hours, &minutes, text);
        DrawChallengeTimeLeft(scene, text);
        if (IsWindowClosed(scene) && days <= 0 && hours <= 0 && minutes <= 0)
            SetFooterButton(scene, CENTER_BUTTON_STORE_ENTER, 0, 0);
    }
    ShowWifiErrorWhenClosed(scene, gCenterStepLeaveChallengeOffline, gNoCallback);
}
