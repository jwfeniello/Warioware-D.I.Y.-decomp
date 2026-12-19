/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetWeeklyGameCount ov005_021f0938_usa_context
#define CanEnterChallenge ov005_021f0880_usa_context
#define SetBigNameGameCount ov005_021f0a5c_usa_context
#define ShowStoreMenuHelp ov005_021f15f4_usa_context
#define HasEnteredChallenge target_021f0774
#define ShowHint target_021fc71c
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define IsStoreClosed target_021efa54
#define IsChallengeOver target_021f0800
/* NAMES END */
#include "wwdiy/center.h"
void ShowHint();
extern unsigned char gMessageBank[];
extern int GetMessageString();
extern int IsStoreClosed();
extern int HasEnteredChallenge();
extern int IsChallengeOver();
extern CenterWork *gCenterWork;

/* Sets the number of Weekly Games and starts their list over; a count the
 * list has no room for becomes 0. */
void SetWeeklyGameCount(CenterScene *scene, int count) {
    gCenterWork->store.weeklyLoaded = 0;
    if (count > CENTER_WEEKLY_GAMES) {
        gCenterWork->store.weeklyCount = 0;
        return;
    }
    gCenterWork->store.weeklyCount = count;
}

/* Can the player send in a game now? There must be an open challenge that
 * is not over and was not entered before. */
int CanEnterChallenge(CenterScene *scene) {
    if (gCenterWork->store.contestCount <= 0) {
        return 0;
    }
    if (HasEnteredChallenge(scene) != 0) {
        return 0;
    }
    if (IsChallengeOver(scene) == 0) {
        return 1;
    }
    return 0;
}

/* The same as SetWeeklyGameCount for the Big Name Games. */
void SetBigNameGameCount(CenterScene *scene, int count) {
    gCenterWork->store.bigNameLoaded = 0;
    if (count > CENTER_BIG_NAME_GAMES) {
        gCenterWork->store.bigNameCount = 0;
        return;
    }
    gCenterWork->store.bigNameCount = count;
}

/* The help text of the store's menu for the choice: "There are all sorts of
 * games available!" (0x28) or closed (0x29); for the challenge "There are
 * no challenges going on right now" (0x27), "Thanks for entering!" (0x26)
 * or "Send in a winning game ..." (0x25). */
void ShowStoreMenuHelp(CenterScene *scene) {
    int message;

    if (scene->storeChoice == 0) {
        if (IsStoreClosed() != 0) {
            message = CENTER_MESSAGE(0x29);
        } else {
            message = CENTER_MESSAGE(0x28);
        }
    } else if (gCenterWork->store.contestCount <= 0) {
        message = CENTER_MESSAGE(0x27);
    } else if (HasEnteredChallenge(scene) != 0) {
        message = CENTER_MESSAGE(0x26);
    } else {
        message = CENTER_MESSAGE(0x25);
    }
    ShowHint(scene, GetMessageString(gMessageBank, message), 0);
}
