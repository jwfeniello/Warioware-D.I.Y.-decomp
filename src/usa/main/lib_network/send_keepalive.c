/* GameSpy qr2: keeps the connection to the master server open. */
#include "wwdiy/net_stack.h"
#include "wwdiy/decls/main_lib_network.h"

extern int qr_add_packet_header();

#define QR2_PACKET_KEEP_ALIVE 8

/* Sends a packet with nothing but the header, so that a router between here
 * and the master server keeps its port open. */
void send_keepalive(Qr2Record *record) {
    Qr2Buffer packet;

    packet.length = 0;
    qr_add_packet_header(&packet, QR2_PACKET_KEEP_ALIVE, record->instanceKey);
    nonport_sendto(record->heartbeatSocket, &packet, packet.length, 0, record->masterAddress, 8);
    record->lastKeepAlive = current_time();
}
