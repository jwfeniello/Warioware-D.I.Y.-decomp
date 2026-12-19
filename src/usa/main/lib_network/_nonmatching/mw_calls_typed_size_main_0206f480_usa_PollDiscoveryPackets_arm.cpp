/* GameSpy natneg: the test that finds out what kind of NAT we are behind. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NATify_Think main_0206f480_usa_PollDiscoveryPackets
#define gNatifyBuffer target_021cd254
#define NATify_GetLocalPort_0206f448 target_0206f448
#define gNatifyReceived target_021cd208
#define gNatNegMagic target_020c5b48
#define CanReceiveOnSocket target_02050380
#define nonport_recvfrom target_020500fc
#define memcmp target_020a8d1c
#define NATify_GetLocalIP_0206f3e4 target_0206f3e4
#define OutputMapping target_0206f47c
/* NAMES END */
#include "wwdiy/net_stack.h"

/* Which answers have arrived: from the server the question went to, from
 * another of its addresses and from another port, and the address each of
 * the four mapping servers saw. */
struct NatifyReceived {
  int map1b, otherPort, otherAddress, sameAddress, map2, map3, map1a;
};

struct AddressMapping {
  int privateIp;
  u16 privatePort;
  u16 unused06;
  u32 publicIp;
  u16 publicPort;
  u16 unused0E;
};

/* What the test learns. The two flags start as 1 and say whether packets
 * from other addresses or ports are kept out. */
struct NatTest {
  u8 unused00[0x80];
  int ipRestricted;   // 0x80
  int portRestricted; // 0x84
  u8 unused88[0x94 - 0x88];
  AddressMapping mappings[4]; // 0x94
};

/* Bytes of a natneg packet. */
enum {
  NN_AT_TYPE = 7,
  NN_AT_COOKIE = 8,
  NN_AT_PORT_TYPE = 12,
  NN_AT_IP = 15,
  NN_AT_PORT = 19,
  NN_REPLY_SIZE = 21
};
#define NN_PACKET_ERT_TEST 2
#define NN_PACKET_ADDRESS_REPLY 11

struct Packet {
  u8 b[NN_REPLY_SIZE];
};

// Retail keeps the received packet 8 bytes after the sender address buffer.
struct ReceiveFrame {
  u8 from[8];
  Packet packet;
  u8 rest[64];
};

extern "C" NatifyReceived gNatifyReceived;
extern "C" u8 gNatifyBuffer[];
extern "C" u8 gNatNegMagic[];
// Several callees push r3 only to keep the stack aligned, and the harness counts
// that as an input. The extra parameters below pass the value retail leaves in
// those registers; the callees never use them.
extern "C" int CanReceiveOnSocket(int, int, int, int);
extern "C" int nonport_recvfrom(int, void *, int, int, void *, int *);
extern "C" int memcmp(const void *, const void *, int);
extern "C" int NATify_GetLocalIP_0206f3e4(int, int, int, int);
extern "C" int NATify_GetLocalPort_0206f448(int);
extern "C" void OutputMapping(AddressMapping *);

/* Reads the packets that have arrived and notes what they say. 0 when all
 * seven answers are there, 1 while some are missing. Draft: not retail's
 * code. */
extern "C" int NATify_Think(int sock, NatTest *test) {
  int fromLength = 8;
  ReceiveFrame frame;
  NatifyReceived *received = &gNatifyReceived;
  if (received->sameAddress && received->otherAddress && received->otherPort && received->map1a &&
      received->map1b && received->map2 && received->map3)
    return 0;
  int r3 = received->sameAddress;
  while (sock != -1 && CanReceiveOnSocket(sock, 0, 0, r3)) {
    r3 = 0;
    int length = nonport_recvfrom(sock, gNatifyBuffer, 0x200, 0, frame.from, &fromLength);
    if (length == -1)
      break;
    if (memcmp(gNatifyBuffer, gNatNegMagic, 6) != 0)
      return 1;
    if (length < NN_REPLY_SIZE)
      return 1;
    u8 type = gNatifyBuffer[NN_AT_TYPE];
    if (type == NN_PACKET_ERT_TEST) {
      frame.packet = *(Packet *)gNatifyBuffer;
      r3 = (int)&frame.packet.b[20];
      switch (frame.packet.b[NN_AT_PORT_TYPE]) {
      case 1:
        received->sameAddress = 1;
        break;
      case 2:
        test->ipRestricted = 0;
        received->otherAddress = 1;
        break;
      case 3:
        test->portRestricted = 0;
        received->otherPort = 1;
        break;
      }
    } else if (type == NN_PACKET_ADDRESS_REPLY) {
      frame.packet = *(Packet *)gNatifyBuffer;
      // The cookie, sent back as it came, says which server was asked.
      u32 w = frame.packet.b[NN_AT_COOKIE] | (frame.packet.b[NN_AT_COOKIE + 1] << 8) |
              (frame.packet.b[NN_AT_COOKIE + 2] << 16) | ((u32)frame.packet.b[NN_AT_COOKIE + 3] << 24);
      u32 map = ((w >> 24) & 0xff) | ((w >> 8) & 0xff00) | ((w << 8) & 0xff0000) |
                (w << 24);
      switch (map) {
      case 0:
        received->map1a = 1;
        break;
      case 1:
        received->map2 = 1;
        break;
      case 2:
        received->map3 = 1;
        break;
      case 3:
        received->map1b = 1;
        break;
      }
      test->mappings[map].privateIp =
          NATify_GetLocalIP_0206f3e4(map <= 3 ? (int)received : (int)map, 0, 0, frame.packet.b[NN_AT_COOKIE] << 24);
      int low = NATify_GetLocalPort_0206f448(sock);
      int high = NATify_GetLocalPort_0206f448(sock);
      test->mappings[map].privatePort = ((low >> 8) & 0xff) | ((high << 8) & 0xff00);
      test->mappings[map].publicIp = frame.packet.b[NN_AT_IP] | (frame.packet.b[NN_AT_IP + 1] << 8) |
                                     (frame.packet.b[NN_AT_IP + 2] << 16) | ((u32)frame.packet.b[NN_AT_IP + 3] << 24);
      u16 port = frame.packet.b[NN_AT_PORT] | (frame.packet.b[NN_AT_PORT + 1] << 8);
      test->mappings[map].publicPort = ((port >> 8) & 0xff) | ((port << 8) & 0xff00);
      OutputMapping(&test->mappings[map]);
      r3 = frame.packet.b[NN_AT_PORT + 1];
    }
  }
  return 1;
}
