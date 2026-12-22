#include "wwdiy/center.h"
#include "wwdiy/decls/ov005_center_transfer.h"
extern "C" {
extern CenterWork *gCenterWork;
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
