/* GameSpy GP: answer to a direct connection attempt. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gpiPeerAcceptedCallback main_02066b30_usa_m2c_consensus_abi_sweep_sp2p4_natural
#define gpiGetPeerByAddr target_02066524
/* NAMES END */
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
