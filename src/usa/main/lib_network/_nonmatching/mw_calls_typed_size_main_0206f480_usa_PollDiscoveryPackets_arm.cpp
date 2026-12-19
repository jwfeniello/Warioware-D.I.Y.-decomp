/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PollDiscoveryPackets main_0206f480_usa_PollDiscoveryPackets
#define PollDiscoveryPackets_bss_021cd254 target_021cd254
#define NATify_GetLocalPort_0206f448 target_0206f448
#define PollDiscoveryPackets_bss_021cd208 target_021cd208
#define CanReceiveOnSocket target_02050380
#define nonport_recvfrom target_020500fc
#define memcmp target_020a8d1c
#define NATify_GetLocalIP_0206f3e4 target_0206f3e4
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

struct Flags {
  int f0, f4, f8, fc, f10, f14, f18;
};

struct Peer {
  int address;  // 0x94
  u16 port;     // 0x98
  u16 pad;
  u32 id;       // 0x9c
  u16 extra;    // 0xa0
  u16 pad2;
};

struct Session {
  u8 pad[0x80];
  int f80;
  int f84;
  u8 pad2[0x94 - 0x88];
  Peer peers[4];
};

struct Header {
  u8 b[21];
};

// Retail keeps the received header 8 bytes after the sender address buffer.
struct RecvFrame {
  u8 from[8];
  Header h;
  u8 rest[64];
};

extern "C" Flags PollDiscoveryPackets_bss_021cd208;
extern "C" u8 PollDiscoveryPackets_bss_021cd254[];
extern "C" u8 target_020c5b48[];
// Several callees push r3 only to keep the stack aligned, and the harness counts
// that as an input. The extra parameters below pass the value retail leaves in
// those registers; the callees never use them.
extern "C" int CanReceiveOnSocket(int, int, int, int);
extern "C" int nonport_recvfrom(int, void *, int, int, void *, int *);
extern "C" int memcmp(const void *, const void *, int);
extern "C" int NATify_GetLocalIP_0206f3e4(int, int, int, int);
extern "C" int NATify_GetLocalPort_0206f448(int);
extern "C" void target_0206f47c(Peer *);

extern "C" int PollDiscoveryPackets(int sock, Session *s) {
  int fromLen = 8;
  RecvFrame fr;
  Flags *g = &PollDiscoveryPackets_bss_021cd208;
  if (g->fc && g->f8 && g->f4 && g->f18 && g->f0 && g->f10 && g->f14)
    return 0;
  int r3 = g->fc;
  while (sock != -1 && CanReceiveOnSocket(sock, 0, 0, r3)) {
    r3 = 0;
    int n = nonport_recvfrom(sock, PollDiscoveryPackets_bss_021cd254, 0x200, 0, fr.from, &fromLen);
    if (n == -1)
      break;
    if (memcmp(PollDiscoveryPackets_bss_021cd254, target_020c5b48, 6) != 0)
      return 1;
    if (n < 0x15)
      return 1;
    u8 type = PollDiscoveryPackets_bss_021cd254[7];
    if (type == 2) {
      fr.h = *(Header *)PollDiscoveryPackets_bss_021cd254;
      r3 = (int)&fr.h.b[20];
      switch (fr.h.b[12]) {
      case 1:
        g->fc = 1;
        break;
      case 2:
        s->f80 = 0;
        g->f8 = 1;
        break;
      case 3:
        s->f84 = 0;
        g->f4 = 1;
        break;
      }
    } else if (type == 0xb) {
      fr.h = *(Header *)PollDiscoveryPackets_bss_021cd254;
      u32 w = fr.h.b[8] | (fr.h.b[9] << 8) | (fr.h.b[10] << 16) | ((u32)fr.h.b[11] << 24);
      u32 idx = ((w >> 24) & 0xff) | ((w >> 8) & 0xff00) | ((w << 8) & 0xff0000) |
                (w << 24);
      switch (idx) {
      case 0:
        g->f18 = 1;
        break;
      case 1:
        g->f10 = 1;
        break;
      case 2:
        g->f14 = 1;
        break;
      case 3:
        g->f0 = 1;
        break;
      }
      s->peers[idx].address =
          NATify_GetLocalIP_0206f3e4(idx <= 3 ? (int)g : (int)idx, 0, 0, fr.h.b[8] << 24);
      int lo = NATify_GetLocalPort_0206f448(sock);
      int hi = NATify_GetLocalPort_0206f448(sock);
      s->peers[idx].port = ((lo >> 8) & 0xff) | ((hi << 8) & 0xff00);
      s->peers[idx].id = fr.h.b[15] | (fr.h.b[16] << 8) | (fr.h.b[17] << 16) | ((u32)fr.h.b[18] << 24);
      u16 e = fr.h.b[19] | (fr.h.b[20] << 8);
      s->peers[idx].extra = ((e >> 8) & 0xff) | ((e << 8) & 0xff00);
      target_0206f47c(&s->peers[idx]);
      r3 = fr.h.b[20];
    }
  }
  return 1;
}
