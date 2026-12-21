/* GameSpy GP: whether a profile still has any use. */
#include "wwdiy/gamespy.h"

#define NULL 0

/* Nothing is known of it but the id. */
int gpiCanFreeProfile(GPIProfile *profile)
{
    if (profile != NULL && profile->cache == NULL && profile->buddyStatus == NULL &&
        profile->buddyStatusInfo == NULL && profile->peerSig == NULL &&
        profile->authSig == NULL)
        return 1;
    return 0;
}
