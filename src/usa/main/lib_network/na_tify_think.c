/* GameSpy natneg: the test that finds out what kind of NAT we are behind. */
#include "wwdiy/net_stack.h"

typedef struct NatSocketAddress {
    u8 length;
    u8 family;
    u16 port;
    u32 address;
} NatSocketAddress;

typedef struct AddressMapping {
    u32 privateIp;
    u16 privatePort;        /* 0x04 */
    u32 publicIp;           /* 0x08 */
    u16 publicPort;         /* 0x0C */
} AddressMapping;

/* What the test learns. The two flags start as 1 and say whether packets
 * from other addresses or ports are kept out. */
typedef struct NatTest {
    u8 unused00[0x80];
    int ipRestricted;       /* 0x80 */
    int portRestricted;     /* 0x84 */
    u8 unused88[0x94 - 0x88];
    AddressMapping mappings[4]; /* 0x94 */
} NatTest;

typedef struct NatNegPacket {
    u8 magic[6];            /* 0x00 */
    u8 version;             /* 0x06 */
    u8 type;                /* 0x07 */
    u32 cookie;             /* 0x08: network byte order */
    union {
        struct {
            u8 portType;    /* 0x0C */
            u8 clientIndex;
            u8 useGamePort;
            u8 ip[4];       /* 0x0F */
            u8 port[2];     /* 0x13 */
        } init;
        u8 bytes[64];
    } data;
} NatNegPacket;

#define NN_INIT_PACKET_SIZE 21
#define NN_PACKET_ERT_TEST 2
#define NN_PACKET_ADDRESS_REPLY 11
#define RECEIVE_SIZE 0x200

/* The cookies of the four questions about our address. */
enum { NN_MAP_1A, NN_MAP_2, NN_MAP_3, NN_MAP_1B };

#define NTOHL(x) ((((x) >> 24) & 0xff) | (((x) >> 8) & 0xff00) | \
                  (((x) << 8) & 0xff0000) | (((x) << 24) & 0xff000000))
#define NTOHS(x) ((((x) >> 8) & 0xff) | (((x) << 8) & 0xff00))

/* Which answers have arrived: the address each of the mapping servers saw,
 * and packets from the server the question went to, from another of its
 * addresses and from another port. The order gives retail's addresses. */
static int sMap3Received = 0;
static int sMap2Received = 0;
static int sSameAddressReceived = 0;
static int sOtherAddressReceived = 0;
static int sOtherPortReceived = 0;
static int sMap1BReceived = 0;
static int sMap1AReceived = 0;

extern char gNatifyBuffer[RECEIVE_SIZE];
extern u8 gNatNegMagic[6];
int CanReceiveOnSocket(int sock);
int nonport_recvfrom(int sock, void *buffer, int length, int flags, void *from, int *fromLength);
int memcmp(const void *a, const void *b, unsigned long size);
u32 NATify_GetLocalIP_0206f3e4(void);
u16 NATify_GetLocalPort_0206f448(int sock);
void OutputMapping(AddressMapping *mapping);

/* Reads the packets that have arrived and notes what they say. 0 when all
 * seven answers are there, 1 while some are missing. */
int NATify_Think(int sock, NatTest *test)
{
    NatSocketAddress from;
    int fromLength = sizeof(from);
    int length;
    NatNegPacket packet;
    u32 ip;
    u16 port;

    if (sSameAddressReceived && sOtherAddressReceived && sOtherPortReceived &&
        sMap1AReceived && sMap1BReceived && sMap2Received && sMap3Received)
        return 0;

    if (sock != -1 && CanReceiveOnSocket(sock)) do {
        u8 type;

        length = nonport_recvfrom(sock, gNatifyBuffer, RECEIVE_SIZE, 0, &from, &fromLength);
        if (length == -1)
            break;
        if (memcmp(gNatifyBuffer, gNatNegMagic, sizeof(gNatNegMagic)) != 0)
            return 1;
        type = ((NatNegPacket *)gNatifyBuffer)->type;
        if (length < NN_INIT_PACKET_SIZE)
            return 1;

        if (type == NN_PACKET_ERT_TEST) {
            __memcpy(&packet, gNatifyBuffer, NN_INIT_PACKET_SIZE);
            switch (packet.data.init.portType) {
            case 1:
                sSameAddressReceived = 1;
                break;
            case 2:
                test->ipRestricted = 0;
                sOtherAddressReceived = 1;
                break;
            case 3:
                test->portRestricted = 0;
                sOtherPortReceived = 1;
                break;
            }
        } else if (type == NN_PACKET_ADDRESS_REPLY) {
            __memcpy(&packet, gNatifyBuffer, NN_INIT_PACKET_SIZE);
            /* The cookie, sent back as it came, says which server was asked. */
            packet.cookie = NTOHL(packet.cookie);
            switch (packet.cookie) {
            case NN_MAP_1A:
                sMap1AReceived = 1;
                break;
            case NN_MAP_1B:
                sMap1BReceived = 1;
                break;
            case NN_MAP_2:
                sMap2Received = 1;
                break;
            case NN_MAP_3:
                sMap3Received = 1;
                break;
            }
            test->mappings[packet.cookie].privateIp = NATify_GetLocalIP_0206f3e4();
            test->mappings[packet.cookie].privatePort = NTOHS(NATify_GetLocalPort_0206f448(sock));
            __memcpy(&ip, packet.data.init.ip, 4);
            __memcpy(&port, packet.data.init.port, 2);
            test->mappings[packet.cookie].publicIp = ip;
            test->mappings[packet.cookie].publicPort = NTOHS(port);
            OutputMapping(&test->mappings[packet.cookie]);
        }
    } while (sock != -1 && CanReceiveOnSocket(sock));
    return 1;
}
