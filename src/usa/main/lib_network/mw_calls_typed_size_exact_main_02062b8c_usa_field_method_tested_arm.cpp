/* GameSpy GP: what is left of a profile after a disconnect. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gpiDisconnectCleanupProfile main_02062b8c_usa_field_method
#define gsifree target_0205122c
#define ArrayFree target_0204f7b8
#define gpiRemoveProfile target_02067160
#define gpiDisconnect target_02062cfc
/* NAMES END */
#include "wwdiy/gamespy.h"

#define NULL 0

extern "C" void ArrayFree(GSArray *array);
extern "C" void gsifree(void *memory);
extern "C" void gpiRemoveProfile(GPIConnection **connection, GPIProfile *profile);

/* Frees the buddy status and the signatures of a profile and removes it
 * unless the info cache keeps it; the status stays while only buddies are
 * cached. Returns 0 if the profile was removed, which stops the loop over the
 * table, so that gpiDisconnect starts it again. */
extern "C" int gpiDisconnectCleanupProfile(GPIConnection **connection, GPIProfile *profile)
{
    GPIConnection *client = *connection;

    if (profile->buddyStatus != NULL && client->infoCachingBuddyOnly == 0) {
        gsifree(profile->buddyStatus->statusString);
        profile->buddyStatus->statusString = NULL;
        gsifree(profile->buddyStatus->locationString);
        profile->buddyStatus->locationString = NULL;
        gsifree(profile->buddyStatus);
        profile->buddyStatus = NULL;
    }
    if (profile->buddyStatusInfo != NULL && client->infoCachingBuddyOnly == 0) {
        gsifree(profile->buddyStatusInfo->richStatus);
        profile->buddyStatusInfo->richStatus = NULL;
        gsifree(profile->buddyStatusInfo->gameType);
        profile->buddyStatusInfo->gameType = NULL;
        gsifree(profile->buddyStatusInfo->gameVariant);
        profile->buddyStatusInfo->gameVariant = NULL;
        gsifree(profile->buddyStatusInfo->gameMapName);
        profile->buddyStatusInfo->gameMapName = NULL;
        if (profile->buddyStatusInfo->extendedInfoKeys != NULL) {
            ArrayFree(profile->buddyStatusInfo->extendedInfoKeys);
            profile->buddyStatusInfo->extendedInfoKeys = NULL;
        }
        gsifree(profile->buddyStatusInfo);
        profile->buddyStatusInfo = NULL;
    }
    gsifree(profile->authSig);
    profile->authSig = NULL;
    gsifree(profile->peerSig);
    profile->peerSig = NULL;
    profile->requestCount = 0;
    if (profile->cache == NULL ||
        (client->infoCachingBuddyOnly == 1 && profile->buddyStatus == NULL &&
         profile->buddyStatusInfo == NULL)) {
        gpiRemoveProfile(connection, profile);
        return 0;
    }
    return 1;
}
