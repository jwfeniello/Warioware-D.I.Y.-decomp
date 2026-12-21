/* GameSpy GP: the table of known profiles. */
#include "wwdiy/gamespy.h"

GSHashTable *TableNew(int elementSize, int bucketCount, int (*hash)(const void *, int),
                      int (*compare)(const void *, const void *),
                      void (*freeElement)(void *));
int gpiProfilesTableHash(const void *profile, int bucketCount);
int gpiProfilesTableCompare(const void *a, const void *b);
void gpiProfilesTableFree(void *profile);

#define PROFILE_BUCKETS 4

int gpiInitProfiles(GPIConnection **connection)
{
    GPIConnection *client = *connection;

    client->buddyCount = 0;
    client->profileCount = 0;
    client->profiles = TableNew(sizeof(GPIProfile), PROFILE_BUCKETS, gpiProfilesTableHash,
                                gpiProfilesTableCompare, gpiProfilesTableFree);
    if (client->profiles != 0)
        return 1;
    return 0;
}
