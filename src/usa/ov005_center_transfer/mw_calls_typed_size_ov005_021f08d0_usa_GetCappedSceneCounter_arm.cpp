/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetChallengeThemeNumber ov005_021f08d0_usa_GetCappedSceneCounter
#define ParseNumberText target_021dea28
/* NAMES END */
#include "wwdiy/center.h"
extern "C" {
extern CenterWork *gCenterWork;
unsigned ParseNumberText(char *);
}

/* The theme number of the open design challenge, at most 99; 0 when there is
 * none. It is in the name of the challenge's file. */
extern "C" unsigned GetChallengeThemeNumber() {
    CenterWork *work = gCenterWork;
    if (work->store.contestCount <= 0)
        return 0;
    /* The sum through an int keeps the additions apart. */
    unsigned theme =
        ParseNumberText((char *)((int)&work->store.contestFile + CENTER_FILE_NUMBER));
    return theme < 100 ? theme : 99;
}
