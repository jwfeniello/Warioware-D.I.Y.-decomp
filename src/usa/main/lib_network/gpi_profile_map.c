/* GameSpy GP: loop over the known profiles. */
#include "wwdiy/gamespy.h"

typedef struct GPIProfileMapData {
    GPIConnection **connection;
    int (*function)(GPIConnection **connection, GPIProfile *profile, void *data);
    void *data;
} GPIProfileMapData;

extern GPIProfile *TableMapSafe2(GSHashTable *table,
                                 int (*function)(GPIProfile *, GPIProfileMapData *),
                                 GPIProfileMapData *data);
extern int gpiProfileMapCallback(GPIProfile *profile, GPIProfileMapData *map);

/* Calls a function for every profile until one call returns 0; returns whether
 * it got through all of them. */
int gpiProfileMap(GPIConnection **connection,
                  int (*function)(GPIConnection **, GPIProfile *, void *), void *data)
{
    GPIConnection *client = *connection;
    GPIProfileMapData map;

    map.function = function;
    map.data = data;
    map.connection = connection;
    return TableMapSafe2(client->profiles, gpiProfileMapCallback, &map) == 0;
}
