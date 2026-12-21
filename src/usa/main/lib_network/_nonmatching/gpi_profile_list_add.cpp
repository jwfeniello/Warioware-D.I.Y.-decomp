/* GameSpy GP: adding a profile to the table. Draft: the build uses the retail
 * code; the clearing of the new profile differs. */
#include "wwdiy/gamespy.h"

extern "C" int gpiGetProfile(GPIConnection **connection, int profileId, GPIProfile **profile);
extern "C" void TableEnter(GSHashTable *table, const GPIProfile *profile);

/* Returns the profile with this id, which is created if it is not known; NULL
 * for an invalid id or without memory. */
extern "C" GPIProfile *gpiProfileListAdd(GPIConnection **connection, int profileId)
{
    GPIConnection *client = *connection;
    GPIProfile *profile;
    unsigned int newProfile[sizeof(GPIProfile) / 4];
    int i;

    if (profileId <= 0)
        return 0;
    if (gpiGetProfile(connection, profileId, &profile))
        return profile;
    for (i = 0; i < 8; i++)
        newProfile[i] = 0;
    newProfile[0] = profileId;
    TableEnter(client->profiles, (GPIProfile *)newProfile);
    client->profileCount += 1;
    if (gpiGetProfile(connection, profileId, &profile))
        return profile;
    return 0;
}
