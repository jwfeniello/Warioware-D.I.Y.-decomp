/* GameSpy ghttp: the state machine of a request. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ghiProcessConnection main_02059e60_usa_m2c_consensus_sweep_sp2p4_natural
#define CanReceiveOnSocket target_02050380
#define ghiFreeConnection target_02057bc0
#define ghiCallCompletedCallback target_02057464
#define ghiRedirectConnection target_02057dc8
#define ghiHandleStatus target_02059da4
#define ghiDoSocketInit target_0205be6c
#define ghiDoHostLookup target_0205bf04
#define ghiDoLookupPending target_0205bfe0
#define ghiDoConnecting target_0205c05c
#define ghiDoSecuringSession target_0205c2c4
#define ghiDoSendingRequest target_0205c430
#define ghiDoPosting target_0205c708
#define ghiDoWaiting target_0205c7e8
#define ghiDoReceivingStatus target_0205c994
#define ghiDoReceivingHeaders target_0205ce00
#define ghiDoReceivingFile target_0205d320
/* NAMES END */
#include "wwdiy/gamespy.h"

int CanReceiveOnSocket(int socket);
int ghiFreeConnection(GHIConnection *connection);
void ghiCallCompletedCallback(GHIConnection *connection);
void ghiRedirectConnection(GHIConnection *connection);
void ghiHandleStatus(GHIConnection *connection);
void ghiDoSocketInit(GHIConnection *connection);
void ghiDoHostLookup(GHIConnection *connection);
void ghiDoLookupPending(GHIConnection *connection);
void ghiDoConnecting(GHIConnection *connection);
void ghiDoSecuringSession(GHIConnection *connection);
void ghiDoSendingRequest(GHIConnection *connection);
void ghiDoPosting(GHIConnection *connection);
void ghiDoWaiting(GHIConnection *connection);
void ghiDoReceivingStatus(GHIConnection *connection);
void ghiDoReceivingHeaders(GHIConnection *connection);
void ghiDoReceivingFile(GHIConnection *connection);

/* Lets a request work on: each state that finishes goes over to the next. A
 * request that is done tells its user and gives its slot back. Returns
 * whether it was done. */
int ghiProcessConnection(GHIConnection *connection)
{
    int completed;

    if (connection->processing != 0)
        return 0;
    connection->processing = 1;
    if (connection->state == GHTTPSocketInit)
        ghiDoSocketInit(connection);
    if (connection->state == GHTTPHostLookup)
        ghiDoHostLookup(connection);
    if (connection->state == GHTTPLookupPending)
        ghiDoLookupPending(connection);
    if (connection->state == GHTTPConnecting)
        ghiDoConnecting(connection);
    if (connection->state == GHTTPSecuringSession)
        ghiDoSecuringSession(connection);
    if (connection->state == GHTTPSendingRequest)
        ghiDoSendingRequest(connection);
    if (connection->state == GHTTPPosting)
        ghiDoPosting(connection);
    if (connection->state == GHTTPWaiting)
        ghiDoWaiting(connection);
    if (connection->state == GHTTPReceivingStatus)
        ghiDoReceivingStatus(connection);
    if (connection->state == GHTTPReceivingHeaders)
        ghiDoReceivingHeaders(connection);
    if (connection->state == GHTTPReceivingFile)
        ghiDoReceivingFile(connection);
    if (connection->redirectURL != 0)
        ghiRedirectConnection(connection);
    completed = connection->completed;
    /* A canceled request waits until the socket has nothing more to say. */
    if (connection->result == GHTTPRequestCancelled && completed == 0) {
        if (CanReceiveOnSocket(connection->socket) == 0)
            connection->completed = 1;
    }
    if (connection->completed == 0) {
        connection->processing = 0;
    } else {
        ghiHandleStatus(connection);
        ghiCallCompletedCallback(connection);
        ghiFreeConnection(connection);
    }
    return completed;
}
