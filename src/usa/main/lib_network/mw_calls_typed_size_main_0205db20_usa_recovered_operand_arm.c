/* GameSpy GP: the status of one buddy. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gpGetBuddyStatus main_0205db20_usa_recovered_operand
#define gpiSetErrorString target_0206a260
#define str_Invalid_index target_020c48dc
#define strzcpy target_02069ec4
#define str_Invalid_status target_020c48cc
#define gpiFindBuddy target_020672cc
#define memset target_020a8cb0
/* NAMES END */
#include "wwdiy/gamespy.h"

#define NULL 0

extern char str_Invalid_status[];
extern char str_Invalid_index[];
GPIProfile *gpiFindBuddy(GPIConnection **connection, int index);
void memset(void *memory, int value, int size);
void strzcpy(char *destination, const char *source, int size);
void gpiSetErrorString(GPIConnection **connection, const char *text);

/* Copies what is known about the buddy with this index. A buddy who is
 * offline by the newer status has no texts; everyone else is described by
 * the old text status. */
int gpGetBuddyStatus(GPIConnection **connection, int index, GPBuddyStatus *status)
{
    GPIConnection *client;
    GPIProfile *profile;
    int buddyCount;

    if (connection == NULL || (client = *connection) == NULL)
        return GP_PARAMETER_ERROR;
    if (client->simulation != 0) {
        memset(status, 0, sizeof(GPBuddyStatus));
        return GP_NO_ERROR;
    }
    if (status == NULL) {
        gpiSetErrorString(connection, str_Invalid_status);
        return GP_PARAMETER_ERROR;
    }
    buddyCount = client->buddyCount;
    if (index < 0 || index >= buddyCount) {
        gpiSetErrorString(connection, str_Invalid_index);
        return GP_PARAMETER_ERROR;
    }
    profile = gpiFindBuddy(connection, index);
    if (profile == NULL) {
        gpiSetErrorString(connection, str_Invalid_index);
        return GP_PARAMETER_ERROR;
    }
    if (profile->buddyStatusInfo != NULL && profile->buddyStatusInfo->statusState == 0) {
        status->profile = profile->profileId;
        status->status = profile->buddyStatusInfo->statusState;
        status->statusString[0] = 0;
        status->locationString[0] = 0;
        status->ip = profile->buddyStatusInfo->buddyIp;
        status->port = profile->buddyStatusInfo->buddyPort;
        status->quietModeFlags = profile->buddyStatusInfo->quietModeFlags;
    } else {
        status->profile = profile->profileId;
        status->status = profile->buddyStatus->status;
        if (profile->buddyStatus->statusString == NULL)
            status->statusString[0] = 0;
        else
            strzcpy(status->statusString, profile->buddyStatus->statusString,
                    sizeof(status->statusString));
        if (profile->buddyStatus->locationString == NULL)
            status->locationString[0] = 0;
        else
            strzcpy(status->locationString, profile->buddyStatus->locationString,
                    sizeof(status->locationString));
        status->ip = profile->buddyStatus->ip;
        status->port = profile->buddyStatus->port;
        status->quietModeFlags = profile->buddyStatus->quietModeFlags;
    }
    return GP_NO_ERROR;
}
