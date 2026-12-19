/* GameSpy GP: deleting a buddy. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gpiDeleteBuddy main_02060814_usa_m2c_abi_sweep_sp2p4_byte
#define gsifree target_0205122c
#define gpiAppendStringToBuffer target_02060b9c
#define gpiRemoveProfile target_02067160
#define gpiProfileMap target_0206723c
#define gpiFixBuddyIndices target_020607d0
#define gpiCanFreeProfile target_02067394
#define gpiAppendIntToBuffer target_02060bcc
#define ArrayFree target_0204f7b8
#define gpiSetErrorString target_0206a260
#define str_Invalid_profile target_020c4b78
#define str_sesskey_020c4a08 target_020c4a08
#define str_final_020c4a2c target_020c4a2c
#define str_delbuddy target_020c4bb8
#define str_delprofileid target_020c4bc4
#define gpiGetProfile target_02066fe0
/* NAMES END */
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
