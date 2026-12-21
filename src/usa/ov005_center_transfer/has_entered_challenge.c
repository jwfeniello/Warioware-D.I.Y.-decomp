#include "wwdiy/center.h"
extern unsigned char gSaveRecord2000[];
extern CenterWork *gCenterWork;
unsigned int GetChallengeThemeNumber(CenterScene *);
/* SaveRecord.unknown2d7f: the theme number of the last challenge entered. */
#define SAVE_CHALLENGE_THEME (0x2D7F - SAVE_RECORD_2000)

/* Has the player entered the open design challenge? Yes when the mark in
 * "contest_us" names its theme, when a game is sent already, or when the
 * save remembers the theme. */
int HasEnteredChallenge(CenterScene *scene) {
    unsigned char savedTheme;
    CenterWork *work = gCenterWork;
    if (work->store.contestCount == 0) {
        return 0;
    }
    if ((work->store.markExists != 0) && (work->store.markTheme == GetChallengeThemeNumber(scene))) {
        return 1;
    }
    if (gCenterWork->store.contestEntry.exists != 0) {
        return 1;
    }
    savedTheme = gSaveRecord2000[SAVE_CHALLENGE_THEME];
    if (savedTheme == GetChallengeThemeNumber(scene)) {
        return 1;
    }
    return 0;
}
