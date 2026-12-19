/* GameSpy GP: the state machine of a direct connection. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gpiProcessPeer main_020662d4_usa_context
#define gpiCheckTimedOutPeerOperations target_0206620c
#define gpiProcessPeerInitiatingConnection target_02065864
#define gpiProcessPeerAcceptingConnection target_02065b74
#define gpiProcessPeerConnected target_02065e90
/* NAMES END */
#include "wwdiy/gamespy.h"

void gpiCheckTimedOutPeerOperations(GPIConnection **connection, GPIPeer *peer);
extern int gpiProcessPeerInitiatingConnection(GPIConnection **connection, GPIPeer *peer);
extern int gpiProcessPeerAcceptingConnection(GPIConnection **connection, GPIPeer *peer);
extern int gpiProcessPeerConnected(GPIConnection **connection, GPIPeer *peer);

/* Lets the connection to another client work on; returns a GPResult. */
int gpiProcessPeer(GPIConnection **connection, GPIPeer *peer)
{
    int state = peer->state;
    int result = GP_NO_ERROR;

    if (state == GPI_PEER_NOT_CONNECTED)
        return GP_NETWORK_ERROR;
    if (state != GPI_PEER_CONNECTED) {
        if (peer->initiated != 0)
            result = gpiProcessPeerInitiatingConnection(connection, peer);
        else
            result = gpiProcessPeerAcceptingConnection(connection, peer);
    }
    if (result == GP_NO_ERROR && peer->state == GPI_PEER_CONNECTED) {
        result = gpiProcessPeerConnected(connection, peer);
        gpiCheckTimedOutPeerOperations(connection, peer);
    }
    return result;
}
