/* GameSpy qr2: keeps the connection to the master server open. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define send_keepalive main_020726ec_usa_m2c_sweep_sp2p4_frame_584
#define nonport_sendto target_02050140
#define qr_add_packet_header target_020716c4
#define current_time target_02050664
/* NAMES END */
#include "wwdiy/net_stack.h"

int nonport_sendto();
extern int qr_add_packet_header();
u32 current_time();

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
