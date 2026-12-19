/* GameSpy GP: small helpers of the presence client. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gpiResetProfile main_0205e354_usa
#define gpiAppendStringToBuffer main_02060b9c_usa_call
#define gpiSendOrBufferChar main_02060ce0_usa_call
#define gpiSendOrBufferString main_02060de8_usa_call
#define gpiSendLocalInfo main_02063b68_usa_call
#define gpiSendUserInfo main_02063ba8_usa_call
#define gpiStatusInfoKeyFree main_02064c80_usa_call
#define gpiFreeMessage main_0206656c_usa_call
#define gpiPeerPingReplyCallback main_02066b60_usa_call
#define gpiProfilesTableCompare main_02066c54_usa_body
#define gpiProfileMapCallback main_02067220_usa_call
#define gpiRemoveBuddyStatus main_020672fc_usa_call
#define gpiRemoveBuddyStatusInfo main_02067330_usa_call
#define gsifree target_0205122c
#define strlen target_020ab40c
#define ArrayFree target_0204f7b8
#define gpiAppendStringToBufferLen target_02060af8
#define gpiSendOrBufferStringLen target_02060ce8
#define gpiReset target_0205e374
#define gpiAddLocalInfo target_02063a80
#define gpiProfileMap target_0206723c
/* NAMES END */
#include "wwdiy/gamespy.h"

extern void ArrayFree(GSArray *array);
extern void gsifree(void *memory);
extern int gpiAppendStringToBufferLen(GPIConnection **connection, GPIBuffer *buffer,
                                      const char *text, int length);
extern int target_02060b9c(GPIConnection **connection, GPIBuffer *buffer,
                                   const char *text);  /* gpiAppendStringToBuffer */
extern int gpiSendOrBufferStringLen(GPIConnection **connection, GPIPeer *peer,
                                    const char *text, int length);
extern int strlen(const char *text);

/* Makes a known profile a stranger again (gpiReset does it for all). */
int gpiResetProfile(GPIConnection **connection, GPIProfile *profile)
{
    profile->buddyStatus = 0;
    profile->buddyStatusInfo = 0;
    profile->authSig = 0;
    profile->requestCount = 0;
    profile->peerSig = 0;
    return 1;
}

int gpiAppendStringToBuffer(GPIConnection **connection, GPIBuffer *buffer,
                            const char *text)
{
    return gpiAppendStringToBufferLen(connection, buffer, text, strlen(text));
}

/* Does nothing in this build. */
int gpiSendOrBufferChar(void)
{
    return GP_NO_ERROR;
}

int gpiSendOrBufferString(GPIConnection **connection, GPIPeer *peer, const char *text)
{
    return gpiSendOrBufferStringLen(connection, peer, text, strlen(text));
}

/* Queues a changed field of the own profile; gpiAddLocalInfo sends it. */
int gpiSendLocalInfo(GPIConnection **connection, const char *key, const char *value)
{
    GPIConnection *client = *connection;
    int result;

    result = target_02060b9c(connection, &client->updateproBuffer, key);
    if (result == 0) {
        result = target_02060b9c(connection, &client->updateproBuffer, value);
        if (result == 0)
            return GP_NO_ERROR;
    }
    return result;
}

/* The same for the fields that belong to the user, not to the profile. */
int gpiSendUserInfo(GPIConnection **connection, const char *key, const char *value)
{
    GPIConnection *client = *connection;
    int result;

    result = target_02060b9c(connection, &client->updateuiBuffer, key);
    if (result == 0) {
        result = target_02060b9c(connection, &client->updateuiBuffer, value);
        if (result == 0)
            return GP_NO_ERROR;
    }
    return result;
}

void gpiStatusInfoKeyFree(GPIKey *key)
{
    gsifree(key->name);
    key->name = 0;
    gsifree(key->value);
    key->value = 0;
}

void gpiFreeMessage(GPIMessage *message)
{
    gsifree(message->buffer.buffer);
    message->buffer.buffer = 0;
}

/* Pings of the UDP engine are not used by GP. */
void gpiPeerPingReplyCallback(void)
{
}

int gpiProfilesTableCompare(const GPIProfile *a, const GPIProfile *b)
{
    return a->profileId - b->profileId;
}

/* What gpiProfileMap hands to the table's loop. */
typedef struct GPIProfileMapData {
    GPIConnection **connection;
    int (*function)(GPIConnection **connection, GPIProfile *profile, void *data);
    void *data;
} GPIProfileMapData;

int gpiProfileMapCallback(GPIProfile *profile, GPIProfileMapData *map)
{
    return map->function(map->connection, profile, map->data);
}

/* Frees both kinds of buddy status; the profile is no buddy any more. */
void gpiRemoveBuddyStatus(GPIBuddyStatus *status)
{
    gsifree(status->locationString);
    status->locationString = 0;
    gsifree(status->statusString);
    status->statusString = 0;
    gsifree(status);
}

void gpiRemoveBuddyStatusInfo(GPIBuddyStatusInfo *info)
{
    gsifree(info->richStatus);
    info->richStatus = 0;
    gsifree(info->gameType);
    info->gameType = 0;
    gsifree(info->gameVariant);
    info->gameVariant = 0;
    gsifree(info->gameMapName);
    info->gameMapName = 0;
    ArrayFree(info->extendedInfoKeys);
    info->extendedInfoKeys = 0;
    gsifree(info);
}
