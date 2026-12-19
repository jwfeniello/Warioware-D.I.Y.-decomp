/* GameSpy GP: the list of direct connections and their operations. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gpiRemovePeer main_0206639c_usa_m2c_abi_sweep_sp2p4_natural
#define gpiAddPeer main_02066588_usa_m2c_abi_sweep_sp2p4_natural
#define gpiPeerAddOp main_02066b64_usa_m2c_abi_sweep_sp2p4_natural
#define ArrayDeleteAt target_0204f97c
#define gpiSendServerBuddyMessage target_0205ffb4
#define memset target_020a8cb0
#define gpiDestroyPeer target_02066350
#define gsimalloc target_020511fc
#define ArrayNew target_0204f760
#define ArrayLength target_0204f800
#define gsiTimeInSec target_02050548
#define ArrayNth target_0204f808
#define gpiFreeMessage target_0206656c
/* NAMES END */
#include "wwdiy/gamespy.h"

#define NULL 0

void ArrayDeleteAt(GSArray *array, int index);
void gpiSendServerBuddyMessage(GPIConnection **connection, int profileId, int type,
                               const char *text);
void memset(void *memory, int value, unsigned int size);
extern int gpiDestroyPeer(GPIConnection **connection, GPIPeer *peer);
void *gsimalloc(unsigned int size);
GSArray *ArrayNew(int elementSize, int count, void (*freeElement)(void *));
int ArrayLength(GSArray *array);
int gsiTimeInSec(int unused);
void *ArrayNth(GSArray *array, int index);
void gpiFreeMessage(void *message);

#define PEER_TIMEOUT 10000 /* seconds */

/* Takes a peer out of the list and frees it. Buddy messages that did not get
 * through yet go over the server instead. */
void gpiRemovePeer(GPIConnection **connection, GPIPeer *peer)
{
    GPIConnection *client = *connection;
    GPIPeer *previous;
    GPIMessage *message;

    if (peer == NULL)
        return;
    previous = client->peers;
    if (previous == NULL)
        return;
    if (previous == peer) {
        client->peers = peer->next;
    } else {
        while (previous->next != peer) {
            if (previous->next == NULL)
                return;
            previous = previous->next;
        }
        previous->next = peer->next;
    }
    while (ArrayLength(peer->messages) != 0) {
        message = ArrayNth(peer->messages, 0);
        if (message->type < GPI_BM_NUM_TYPES)
            gpiSendServerBuddyMessage(connection, peer->profile, message->type,
                                      message->buffer.buffer + message->start);
        ArrayDeleteAt(peer->messages, 0);
    }
    gpiDestroyPeer(connection, peer);
}

/* Starts an entry for a direct connection to a profile; NULL without
 * memory. */
GPIPeer *gpiAddPeer(GPIConnection **connection, int profileId, int isInitiated)
{
    GPIConnection *client = *connection;
    GPIPeer *peer = gsimalloc(sizeof(GPIPeer));

    if (peer == NULL)
        return NULL;
    memset(peer, 0, sizeof(GPIPeer));
    peer->state = GPI_PEER_NOT_CONNECTED;
    peer->initiated = isInitiated;
    peer->profile = profileId;
    peer->timeout = gsiTimeInSec(0) + PEER_TIMEOUT;
    peer->next = client->peers;
    peer->messages = ArrayNew(sizeof(GPIMessage), 0, gpiFreeMessage);
    client->peers = peer;
    peer->firstOp = NULL;
    peer->lastOp = NULL;
    peer->opList = NULL;
    return peer;
}

/* Puts an operation at the end of a peer's queue. */
void gpiPeerAddOp(GPIPeer *peer, GPIPeerOp *operation)
{
    if (peer != NULL && operation != NULL) {
        GPIPeerOp *last;
        GPIPeerOp *first;

        if (peer->opList == NULL) {
            peer->firstOp = operation;
            peer->lastOp = operation;
            peer->opList = operation;
            return;
        }
        last = peer->lastOp;
        first = peer->firstOp;
        if (first == last) {
            first->next = operation;
            peer->lastOp = operation;
            return;
        }
        last->next = operation;
        peer->lastOp = operation;
    }
}
