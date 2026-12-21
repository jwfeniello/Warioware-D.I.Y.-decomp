#include "wwdiy/center.h"
extern CenterWork *gCenterWork;
char *GetChallengeText(CenterScene *, int);
void GetChallengeTimeLeft(CenterScene *, int *days, int *hours, int *minutes,
                              const char *contestText);

/* Is the time for entering the open design challenge over? */
int IsChallengeOver(CenterScene *scene) {
    char *text;
    int days;
    int hours;
    int minutes;

    if (gCenterWork->store.contestCount <= 0) {
        return 0;
    }
    days = 0;
    hours = 0;
    minutes = 0;
    text = GetChallengeText(scene, 0);
    GetChallengeTimeLeft(scene, &days, &hours, &minutes, text);
    if ((days <= 0) && (hours <= 0) && (minutes <= 0)) {
        return 1;
    }
    return 0;
}
