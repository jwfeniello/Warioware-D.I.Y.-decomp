/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define qr2_parse_queryA main_020722ec_usa_Function
#define str_02x target_020c69d4
#define qr_add_packet_header target_020716c4
#define qr2_process_ip_verify target_020720d4
#define qr2_check_ip_verify target_02072248
#define qr_process_query target_02071db4
#define STD_TSScanf target_020a67b8
#define handle_public_address target_02071794
#define compute_challenge_response target_020716f4
#define MemCopyBytes target_020a8c44
#define qr_got_recent_message target_02072070
#define qr_process_client_message target_02071f48
#define nonport_sendto target_02050140
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
typedef int s32;
typedef unsigned int u32;

#define I32(p, o) (*(s32 *)((u8 *)(p) + (o)))

struct Packet {
  u8 buf[0x578];
  int len;
};

typedef void (*RawCb)(s8 *, int, int);
typedef void (*KeyCb)(int, s8 *, int);

extern "C" u8 *target_020c5bac;
extern "C" char str_02x[];
extern "C" void qr_add_packet_header(Packet *, int, s8 *);
extern "C" int qr2_process_ip_verify(u8 *, Packet *, int);
extern "C" int qr2_check_ip_verify(u8 *, int, u32);
extern "C" void qr_process_query(u8 *, Packet *, s8 *, int, int);
extern "C" void STD_TSScanf(s8 *, char *, int *);
extern "C" void handle_public_address(u8 *, s8 *);
extern "C" void compute_challenge_response(u8 *, Packet *, s8 *, int);
extern "C" void MemCopyBytes(void *, const void *, int);
extern "C" int qr_got_recent_message(u8 *, u32);
extern "C" void qr_process_client_message(u8 *, s8 *, int);
extern "C" void nonport_sendto(int, u8 *, int, int, int, int);

#define CHECK_KEY() for (int i = 0; i < 4; i++) { if (key[i] != (s8)obj[0x84 + i]) return; }

extern "C" void qr2_parse_queryA(u8 *obj, s8 *buf, int len, int arg) {
  Packet pkt;
  pkt.len = 0;
  if (obj == 0)
    obj = target_020c5bac;
  if (buf[0] == ';') {
    RawCb cb = (RawCb)I32(obj, 0xd4);
    if (cb == 0)
      return;
    cb(buf, len, arg);
    return;
  }
  if (len < 7)
    return;
  if ((u8)buf[0] != 0xfe || (u8)buf[1] != 0xfd)
    return;
  if (I32(obj, 0xb8) > 0)
    I32(obj, 0xb8) = 0;
  int type = buf[2];
  s8 *key = buf + 3;
  s8 *data = buf + 7;
  len -= 7;
  qr_add_packet_header(&pkt, type, key);
  switch (type) {
  case 9:
    if (qr2_process_ip_verify(obj, &pkt, arg) == 0)
      return;
    break;
  case 0:
    if ((obj[0x110] & 0x80) == 0x80) {
      if (len < 4)
        return;
      u32 v = *(u32 *)data;
      data += 4;
      v = ((v >> 24) & 0xff) | ((v >> 8) & 0xff00) | ((v << 8) & 0xff0000) |
          ((v << 24) & 0xff000000);
      len -= 4;
      if (qr2_check_ip_verify(obj, arg, v) == 0)
        return;
    }
    qr_process_query(obj, &pkt, data, len, arg);
    return;
  case 1: {
    CHECK_KEY();

    if (len >= 15) {
      s8 *end = data + len;
      int tmp;
      STD_TSScanf(end - 15, str_02x, &tmp);
      obj[0x110] = tmp;
      if (I32(obj, 0xa8) != 0)
        handle_public_address(obj, end - 13);
    }
    compute_challenge_response(obj, &pkt, data, len);
    break;
  }
  case 2:
    if (len > 0x20)
      len = 0x20;
    pkt.buf[0] = 5;
    MemCopyBytes(pkt.buf + pkt.len, data, len);
    pkt.len += len;
    break;
  case 4:
    if (I32(obj, 0xb8) == -1)
      return;
    CHECK_KEY();

    if (len < 2)
      return;
    I32(obj, 0xb8) = -1;
    ((KeyCb)I32(obj, 0x9c))(data[0], data + 1, I32(obj, 0x10c));
    return;
  case 6: {
    CHECK_KEY();

    if (len < 4)
      return;
    pkt.buf[0] = 7;
    u8 *p = pkt.buf + pkt.len;
    p[0] = data[0];
    p[1] = data[1];
    p[2] = data[2];
    p[3] = data[3];
    pkt.len += 4;
    union {
      u8 b[4];
      u32 w;
    } t;
    t.b[0] = data[0];
    t.b[1] = data[1];
    t.b[2] = data[2];
    t.b[3] = data[3];
    if (qr_got_recent_message(obj, t.w) == 0)
      qr_process_client_message(obj, data + 4, len - 4);
    break;
  }
  default:
    return;
  }
  nonport_sendto(I32(obj, 0), pkt.buf, pkt.len, 0, arg, 8);
}
