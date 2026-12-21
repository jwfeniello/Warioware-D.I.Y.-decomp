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
