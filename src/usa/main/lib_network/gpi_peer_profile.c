/* GameSpy GP: asking for a peer's signature, and removing profiles. */
#include "wwdiy/gamespy.h"

int TableRemove(GSHashTable *table, const void *element);
int gpiSendGetInfo(GPIConnection **connection, int profileId, int operationId);
int gpiAddOperation(GPIConnection **connection, int type, void *data,
                    GPIOperation **operation, int blocking, void *callback, void *param);
int gpiGetProfile(GPIConnection **connection, int profileId, GPIProfile **profile);

/* Asks the server for the profile of a peer, which has the signature that a
 * direct connection needs. */
int gpiPeerGetSig(GPIConnection **connection, GPIPeer *peer)
{
    GPIOperation *operation;
    int result;

    result = gpiAddOperation(connection, GPI_GET_INFO, 0, &operation, 0, 0, 0);
    if (result != GP_NO_ERROR)
        return result;
    result = gpiSendGetInfo(connection, peer->profile, operation->id);
    if (result != GP_NO_ERROR)
        return result;
    peer->state = GPI_PEER_GETTING_SIG;
    return GP_NO_ERROR;
}

void gpiRemoveProfileByID(GPIConnection **connection, int profileId)
{
    GPIProfile *profile;
    GPIConnection *client = *connection;

    if (gpiGetProfile(connection, profileId, &profile) == 0)
        return;
    TableRemove(client->profiles, profile);
}

void gpiRemoveProfile(GPIConnection **connection, GPIProfile *profile)
{
    TableRemove((*connection)->profiles, profile);
}
