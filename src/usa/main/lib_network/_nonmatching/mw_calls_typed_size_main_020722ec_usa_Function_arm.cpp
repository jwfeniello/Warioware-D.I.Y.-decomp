/* GameSpy qr2: packets that arrive at a hosted game. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define qr2_parse_queryA main_020722ec_usa_Function
#define gCurrentQr2 target_020c5bac
#define str_02x target_020c69d4
#define qr_add_packet_header target_020716c4
#define qr2_process_ip_verify target_020720d4
#define qr2_check_ip_verify target_02072248
#define qr_process_query target_02071db4
#define STD_TSScanf target_020a67b8
#define handle_public_address target_02071794
#define compute_challenge_response target_020716f4
#define memcpy target_020a8c44
#define qr_got_recent_message target_02072070
#define qr_process_client_message target_02071f48
#define nonport_sendto target_02050140
/* NAMES END */
#include "wwdiy/net_stack.h"

typedef void (*CdKeyProcess)(s8 *, int, int);
typedef void (*AddErrorCallback)(int, s8 *, void *);

extern "C" Qr2Record *gCurrentQr2;
extern "C" char str_02x[];
extern "C" void qr_add_packet_header(Qr2Buffer *, int, s8 *);
extern "C" int qr2_process_ip_verify(Qr2Record *, Qr2Buffer *, int);
extern "C" int qr2_check_ip_verify(Qr2Record *, int, u32);
extern "C" void qr_process_query(Qr2Record *, Qr2Buffer *, s8 *, int, int);
extern "C" void STD_TSScanf(s8 *, char *, int *);
extern "C" void handle_public_address(Qr2Record *, s8 *);
extern "C" void compute_challenge_response(Qr2Record *, Qr2Buffer *, s8 *, int);
extern "C" void memcpy(void *, const void *, int);
extern "C" int qr_got_recent_message(Qr2Record *, u32);
extern "C" void qr_process_client_message(Qr2Record *, s8 *, int);
extern "C" void nonport_sendto(int, u8 *, int, int, int, int);

/* Packets begin with two magic bytes, the type and the 4-byte instance key. */
#define QR2_MAGIC_1 0xfe
#define QR2_MAGIC_2 0xfd
#define QR2_HEADER_SIZE 7

enum {
  QR2_PACKET_QUERY = 0,
  QR2_PACKET_CHALLENGE = 1,
  QR2_PACKET_ECHO = 2,
  QR2_PACKET_ADD_ERROR = 4,
  QR2_PACKET_ECHO_RESPONSE = 5,
  QR2_PACKET_CLIENT_MESSAGE = 6,
  QR2_PACKET_CLIENT_MESSAGE_ACK = 7,
  QR2_PACKET_PREQUERY_IP_VERIFY = 9
};
#define QR2_OPTION_USE_QUERY_CHALLENGE 0x80

/* Only the master server knows the key of this game. */
#define CHECK_KEY() for (int i = 0; i < 4; i++) { if (key[i] != (s8)record->instanceKey[i]) return; }

/* Handles one packet and sends the answer: queries of players get the state
 * of the game; the rest comes from the master server. `sender` is the
 * address it came from. Draft: not retail's code. */
extern "C" void qr2_parse_queryA(Qr2Record *record, s8 *packet, int length, int sender) {
  Qr2Buffer answer;
  answer.length = 0;
  if (record == 0)
    record = gCurrentQr2;
  if (packet[0] == ';') {
    CdKeyProcess process = (CdKeyProcess)record->cdkeyProcess;
    if (process == 0)
      return;
    process(packet, length, sender);
    return;
  }
  if (length < QR2_HEADER_SIZE)
    return;
  if ((u8)packet[0] != QR2_MAGIC_1 || (u8)packet[1] != QR2_MAGIC_2)
    return;
  if (record->listedState > 0)
    record->listedState = 0;
  int type = packet[2];
  s8 *key = packet + 3;
  s8 *data = packet + QR2_HEADER_SIZE;
  length -= QR2_HEADER_SIZE;
  qr_add_packet_header(&answer, type, key);
  switch (type) {
  case QR2_PACKET_PREQUERY_IP_VERIFY:
    if (qr2_process_ip_verify(record, &answer, sender) == 0)
      return;
    break;
  case QR2_PACKET_QUERY:
    if ((record->backendOptions & QR2_OPTION_USE_QUERY_CHALLENGE) == QR2_OPTION_USE_QUERY_CHALLENGE) {
      if (length < 4)
        return;
      u32 challenge = *(u32 *)data;
      data += 4;
      challenge = ((challenge >> 24) & 0xff) | ((challenge >> 8) & 0xff00) | ((challenge << 8) & 0xff0000) |
                  ((challenge << 24) & 0xff000000);
      length -= 4;
      if (qr2_check_ip_verify(record, sender, challenge) == 0)
        return;
    }
    qr_process_query(record, &answer, data, length, sender);
    return;
  case QR2_PACKET_CHALLENGE: {
    CHECK_KEY();

    // The end of the text holds the options and our public address in hex.
    if (length >= 15) {
      s8 *end = data + length;
      int options;
      STD_TSScanf(end - 15, str_02x, &options);
      record->backendOptions = options;
      if (record->publicAddressCallback != 0)
        handle_public_address(record, end - 13);
    }
    compute_challenge_response(record, &answer, data, length);
    break;
  }
  case QR2_PACKET_ECHO:
    if (length > 0x20)
      length = 0x20;
    answer.data[0] = QR2_PACKET_ECHO_RESPONSE;
    memcpy(answer.data + answer.length, data, length);
    answer.length += length;
    break;
  case QR2_PACKET_ADD_ERROR:
    if (record->listedState == -1)
      return;
    CHECK_KEY();

    if (length < 2)
      return;
    record->listedState = -1;
    ((AddErrorCallback)record->addErrorCallback)(data[0], data + 1, record->userData);
    return;
  case QR2_PACKET_CLIENT_MESSAGE: {
    CHECK_KEY();

    if (length < 4)
      return;
    // Acknowledged each time, but only handed on once.
    answer.data[0] = QR2_PACKET_CLIENT_MESSAGE_ACK;
    u8 *out = answer.data + answer.length;
    out[0] = data[0];
    out[1] = data[1];
    out[2] = data[2];
    out[3] = data[3];
    answer.length += 4;
    union {
      u8 bytes[4];
      u32 word;
    } messageId;
    messageId.bytes[0] = data[0];
    messageId.bytes[1] = data[1];
    messageId.bytes[2] = data[2];
    messageId.bytes[3] = data[3];
    if (qr_got_recent_message(record, messageId.word) == 0)
      qr_process_client_message(record, data + 4, length - 4);
    break;
  }
  default:
    return;
  }
  nonport_sendto(record->heartbeatSocket, answer.data, answer.length, 0, sender, 8);
}
