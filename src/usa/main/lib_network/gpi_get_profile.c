/* GameSpy GP: finding a profile. */
#include "wwdiy/gamespy.h"

extern GPIProfile *TableLookup(GSHashTable *table, const GPIProfile *key);

/* Looks a profile up by its id; returns whether it is known. */
int gpiGetProfile(GPIConnection **connection, int profileId, GPIProfile **profile)
{
    GPIConnection *client = *connection;
    GPIProfile key;
    GPIProfile *found;

    key.profileId = profileId;
    found = TableLookup(client->profiles, &key);
    if (profile != 0)
        *profile = found;
    return found != 0;
}
