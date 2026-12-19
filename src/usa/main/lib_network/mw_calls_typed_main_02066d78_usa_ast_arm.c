/* GameSpy GP: the table of known profiles. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gpiInitProfiles main_02066d78_usa_ast
#define TableNew target_0204fbf4
#define gpiProfilesTableHash target_02066c40
#define gpiProfilesTableCompare target_02066c54
#define gpiProfilesTableFree target_02066c64
/* NAMES END */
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
