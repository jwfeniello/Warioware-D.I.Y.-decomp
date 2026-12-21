/* GameSpy: searches of GP, its error text, and parts of gstats. */
#include "wwdiy/gamespy.h"

/* Variables of gbucket.c; bint and bfloat return the addresses of two of them,
 * which have symbols of their own. */
extern GSBucketValues gBucketValues;
extern int gBucketIntValue;
extern int gBucketFloatValue[];
extern GSStatsSocketData gStatsSocketData;
extern GSStatsState gStatsState;

void nonport_closesocket(int socket);
void nonport_shutdown(int socket, int how);
void gsifree(void *memory);
char *strzcpy(char *destination, const char *source, int size);
void ClosePendingCallbacks(void);
int gpiStartProfileSearch(GPIConnection **connection, GPIOperation *operation);
int gpiInitSearchData(GPIConnection **connection, GPISearchData **data, int type);
int target_02067660(GPIConnection **connection, GPISearchData *data, int blocking,
                   void *callback, void *param);  /* gpiStartSearch */
int gpiProcess(GPIConnection **connection, int blockingOperationId);
int gpiAddOperation(GPIConnection **connection, int type, void *data,
                    GPIOperation **operation, int blocking, void *callback, void *param);

/* Starts a search on the search manager, a server of its own. A blocking one
 * is finished when this returns. */
int gpiStartSearch(GPIConnection **connection, GPISearchData *data, int blocking,
                   void *callback, void *param)
{
    GPIOperation *operation;
    GPIConnection *client = *connection;
    int result;

    client->searchCount++;
    result = gpiAddOperation(connection, GPI_PROFILE_SEARCH, data, &operation, blocking,
                             callback, param);
    if (result != GP_NO_ERROR)
        return result;
    result = gpiStartProfileSearch(connection, operation);
    if (result != GP_NO_ERROR)
        return result;
    if (operation->blocking != 0) {
        result = gpiProcess(connection, operation->id);
        if (result != GP_NO_ERROR)
            return result;
    }
    return GP_NO_ERROR;
}

/* Asks which of the given profiles have us as a buddy. */
int gpiOthersBuddyList(GPIConnection **connection, int *profileIds, int profileCount,
                       int blocking, void *callback, void *param)
{
    GPISearchData *data;
    int result;

    result = gpiInitSearchData(connection, &data, GPI_SEARCH_OTHERS_BUDDY_LIST);
    if (result != GP_NO_ERROR)
        return result;
    data->buddyProfileIds = profileIds;
    data->buddyProfileCount = profileCount;
    result = target_02067660(connection, data, blocking, callback, param);
    if (result != GP_NO_ERROR)
        return result;
    return GP_NO_ERROR;
}

/* Notes a text that describes the last error. */
void gpiSetErrorString(GPIConnection **connection, const char *text)
{
    strzcpy((*connection)->errorString, text, GP_ERROR_STRING_LENGTH);
}

/* Give a number an address, as the bucket functions take all values by
 * pointer. */
int *bint(int value)
{
    gBucketValues.integer = value;
    return &gBucketIntValue;
}

/* low and high are the two words of a double. */
int *bfloat(int low, int high)
{
    gBucketValues.number[0] = low;
    gBucketValues.number[1] = high;
    return gBucketFloatValue;
}

/* Closes the connection to the stats server; requests without an answer fail. */
void CloseStatsConnection(void)
{
    if (gStatsSocketData.socket != GS_NO_SOCKET) {
        nonport_shutdown(gStatsSocketData.socket, GS_SHUTDOWN_BOTH);
        nonport_closesocket(gStatsSocketData.socket);
    }
    gStatsSocketData.socket = GS_NO_SOCKET;
    ClosePendingCallbacks();
    if (gStatsState.receiveBuffer == 0)
        return;
    gsifree(gStatsState.receiveBuffer);
    gStatsState.receiveBuffer = 0;
    gStatsState.receiveBufferSize = 0;
    gStatsState.receivedLength = 0;
}
