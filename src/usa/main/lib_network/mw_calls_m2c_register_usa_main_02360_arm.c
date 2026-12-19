/* GameSpy ghttp: functions on one request, named by its number. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ghttpRequestThink main_0205a3dc_usa_m2c_register
#define ghttpCancelRequest main_0205a3fc_usa_m2c_register
#define ghttpGetHeaders main_0205a414_usa_m2c_register
#define ghiRequestToConnection target_02057d10
#define ghiFreeConnection target_02057bc0
#define ghiProcessConnection target_02059e60
/* NAMES END */
#include "wwdiy/gamespy.h"

void ghiFreeConnection(GHIConnection *connection);
int ghiProcessConnection(GHIConnection *connection);
extern GHIConnection *ghiRequestToConnection(int request);

/* Lets one request work on; 0 if there is no such request. */
int ghttpRequestThink(int request)
{
    GHIConnection *connection = ghiRequestToConnection(request);

    if (connection == 0)
        return 0;
    ghiProcessConnection(connection);
    return 1;
}

/* Ends a request without telling its user. */
void ghttpCancelRequest(int request)
{
    GHIConnection *connection = ghiRequestToConnection(request);

    if (connection == 0)
        return;
    ghiFreeConnection(connection);
}

/* Headers of the answer as one text, NULL before they arrived. */
const char *ghttpGetHeaders(int request)
{
    GHIConnection *connection = ghiRequestToConnection(request);

    if (connection == 0)
        return 0;
    if (connection->state < GHTTPReceivingHeaders)
        return 0;
    if (connection->headerStringIndex >= connection->recvBuffer.length)
        return 0;
    return connection->recvBuffer.data + connection->headerStringIndex;
}
