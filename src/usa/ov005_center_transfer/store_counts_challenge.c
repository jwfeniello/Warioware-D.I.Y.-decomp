#include "wwdiy/center.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_graphics.h"
void ShowHint();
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
