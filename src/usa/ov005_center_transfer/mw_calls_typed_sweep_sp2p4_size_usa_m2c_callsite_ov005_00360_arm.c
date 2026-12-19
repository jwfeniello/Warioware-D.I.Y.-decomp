/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsChallengeOver ov005_021f0800_usa_m2c_callsite_sweep_sp2p4_natural_s
#define GetChallengeText target_021f0910_a2
#define GetChallengeTimeLeft target_021efc98
/* NAMES END */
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
