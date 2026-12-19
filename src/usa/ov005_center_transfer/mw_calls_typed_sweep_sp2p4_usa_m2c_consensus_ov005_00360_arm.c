/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HasEnteredChallenge ov005_021f0774_usa_m2c_consensus_sweep_sp2p4_natural
#define GetChallengeThemeNumber target_021f08d0
#define gSaveRecord2000 target_021a4d24
/* NAMES END */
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
