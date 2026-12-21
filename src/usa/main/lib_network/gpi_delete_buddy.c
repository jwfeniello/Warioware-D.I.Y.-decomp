/* GameSpy GP: deleting a buddy. */
#include "wwdiy/gamespy.h"

#define NULL 0

void ArrayFree();
void gsifree(void *memory);
void gpiRemoveProfile(GPIConnection **connection, GPIProfile *profile);
void gpiProfileMap(GPIConnection **connection,
                   int (*function)(GPIConnection **, GPIProfile *, void *), int data);
void gpiSetErrorString(GPIConnection **connection, const char *text);
extern char str_Invalid_profile[];
extern char str_sesskey_020c4a08[];
extern char str_final_020c4a2c[];
extern char str_delbuddy[];
extern char str_delprofileid[];
int gpiFixBuddyIndices(GPIConnection **connection, GPIProfile *profile, void *data);
int gpiGetProfile(GPIConnection **connection, int profileId, GPIProfile **profile);
int gpiCanFreeProfile(GPIProfile *profile);
void gpiAppendStringToBuffer(GPIConnection **connection, GPIBuffer *buffer, const char *text);
void gpiAppendIntToBuffer(GPIConnection **connection, GPIBuffer *buffer, int value);

/* Forgets a buddy, on the server too if sendRequest is 1, and moves the
 * buddies behind it up one index. */
int gpiDeleteBuddy(GPIConnection **connection, int profileId, int sendRequest)
{
    GPIProfile *profile;
    GPIConnection *client = *connection;
    int index;

    if (gpiGetProfile(connection, profileId, &profile) == 0) {
        gpiSetErrorString(connection, str_Invalid_profile);
        return GP_PARAMETER_ERROR;
    }
    if (sendRequest == 1) {
        gpiAppendStringToBuffer(connection, &client->outputBuffer, str_delbuddy);
        gpiAppendStringToBuffer(connection, &client->outputBuffer, str_sesskey_020c4a08);
        gpiAppendIntToBuffer(connection, &client->outputBuffer, client->sessionKey);
        gpiAppendStringToBuffer(connection, &client->outputBuffer, str_delprofileid);
        gpiAppendIntToBuffer(connection, &client->outputBuffer, profile->profileId);
        gpiAppendStringToBuffer(connection, &client->outputBuffer, str_final_020c4a2c);
    }
    if (profile->buddyStatus != NULL) {
        index = profile->buddyStatus->buddyIndex;
        gsifree(profile->buddyStatus->statusString);
        profile->buddyStatus->statusString = NULL;
        gsifree(profile->buddyStatus->locationString);
        profile->buddyStatus->locationString = NULL;
        gsifree(profile->buddyStatus);
        profile->buddyStatus = NULL;
        if (gpiCanFreeProfile(profile) != 0)
            gpiRemoveProfile(connection, profile);
        client->buddyCount--;
        gpiProfileMap(connection, gpiFixBuddyIndices, index);
    }
    if (profile->buddyStatusInfo != NULL) {
        index = profile->buddyStatusInfo->buddyIndex;
        gsifree(profile->buddyStatusInfo->richStatus);
        profile->buddyStatusInfo->richStatus = NULL;
        gsifree(profile->buddyStatusInfo->gameType);
        profile->buddyStatusInfo->gameType = NULL;
        gsifree(profile->buddyStatusInfo->gameVariant);
        profile->buddyStatusInfo->gameVariant = NULL;
        gsifree(profile->buddyStatusInfo->gameMapName);
        profile->buddyStatusInfo->gameMapName = NULL;
        gsifree(profile->buddyStatusInfo);
        profile->buddyStatusInfo = NULL;
        /* The library's mistake: the pointer was just cleared, so this reads
         * near address 0 and the key list is not freed. */
        if (profile->buddyStatusInfo->extendedInfoKeys != NULL) {
            ArrayFree(profile->buddyStatusInfo->extendedInfoKeys);
            profile->buddyStatusInfo->extendedInfoKeys = NULL;
        }
        if (gpiCanFreeProfile(profile) != 0)
            gpiRemoveProfile(connection, profile);
        client->buddyCount--;
        gpiProfileMap(connection, gpiFixBuddyIndices, index);
    }
    return GP_NO_ERROR;
}
