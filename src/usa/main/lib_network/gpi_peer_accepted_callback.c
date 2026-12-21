/* GameSpy GP: answer to a direct connection attempt. */
#include "wwdiy/gamespy.h"

#define NULL 0

GPIPeer *gpiGetPeerByAddr(GPIConnection **connection, unsigned int ip, short port);

/* The UDP engine calls this when the other side accepted or refused; a peer
 * that cannot be used counts as disconnected. */
void gpiPeerAcceptedCallback(unsigned int ip, short port, int errorCode, int isRejected,
                             GPIConnection **connection)
{
    GPIPeer *peer = gpiGetPeerByAddr(connection, ip, port);

    if (peer != NULL && isRejected != 0)
        peer->state = GPI_PEER_DISCONNECTED;
}
