/* GameSpy GP: finding a profile. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gpiGetProfile main_02066fe0_usa_typed_bounded_names
#define TableLookup target_0204fe2c
/* NAMES END */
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
