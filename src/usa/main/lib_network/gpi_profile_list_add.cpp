/* GameSpy GP: adding a profile to the table. */
#include "wwdiy/gamespy.h"

extern "C" int gpiGetProfile(GPIConnection **connection, int profileId, GPIProfile **profile);
extern "C" void TableEnter(GSHashTable *table, const GPIProfile *profile);

/* Returns the profile with this id, which is created if it is not known; NULL
 * for an invalid id or without memory. */
extern "C" GPIProfile *gpiProfileListAdd(GPIConnection **connection, int profileId)
{
    GPIConnection *client = *connection;
    GPIProfile *profile;

    if (profileId <= 0)
        return 0;
    if (gpiGetProfile(connection, profileId, &profile))
        return profile;
    GPIProfile newProfile = {0};
    newProfile.profileId = profileId;
    newProfile.userId = 0;
    newProfile.cache = 0;
    newProfile.authSig = 0;
    newProfile.peerSig = 0;
    newProfile.requestCount = 0;
    TableEnter(client->profiles, &newProfile);
    client->profileCount++;
    if (gpiGetProfile(connection, profileId, &profile))
        return profile;
    return 0;
}
