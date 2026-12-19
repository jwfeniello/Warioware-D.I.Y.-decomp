/* SSL: reading records, ends of the hashes. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define mustget_change_cipher_spec_and_finished main_020825c4_usa_m2c
#define CPSi_sha1_result main_02083b2c_usa_m2c
#define CPSi_SslGetLength main_02082980_usa_m2c
#define CPSi_sha1_result_prng main_02083b94_usa_m2c
#define CPSi_md5_result main_02083260_usa_m2c
#define CPSi_SslCleanup main_02082cf8_usa_m2c
#define tcp_read_raw_nbytes main_020819c0_usa_m2c
#define char_from_long target_0208330c
#define CPSi_sha1_calc target_02083a74
#define md5_char_from_long target_02082d14
#define CPSi_md5_calc target_020831a8
#define parse_record target_02081cd8
#define gSslSessionCache target_021cf388
#define CPSi_SocConsumeRaw target_0207e3b4
#define try_fill_record target_0208283c
#define MI_CpuFill8 target_0209561c
#define MI_CpuCopy8 target_020956d8
#define gMd5Padding target_020c7a34
#define gSha1Padding target_020c7b74
#define gSha1ZeroPadding target_020c7b75
#define CPSi_TcpReadRaw target_0207e2d4
/* NAMES END */
#include "wwdiy/net_stack.h"

int CPSi_SocConsumeRaw();
int try_fill_record();
int md5_char_from_long();
int CPSi_md5_calc();
int char_from_long();
int CPSi_sha1_calc();
int MI_CpuFill8();
int MI_CpuCopy8();
extern int parse_record();
extern u8 gMd5Padding[];
extern u8 gSha1Padding[];
extern u8 gSha1ZeroPadding[];
extern SslSession gSslSessionCache[SSL_SESSION_CACHE_COUNT];
u8 *CPSi_TcpReadRaw();

#define MD5_DIGEST_SIZE 16
#define SHA1_DIGEST_SIZE 20

/* Reads the two records that end a handshake; 1 if something else comes. */
int mustget_change_cipher_spec_and_finished(CpsSocket *socket) {
    if (parse_record() != SSL_STATE_CHANGE_CIPHER_SPEC) {
        return 1;
    }
    if (parse_record(socket) != SSL_STATE_FINISHED) {
        return 1;
    }
    return 0;
}

/* Ends a SHA-1: pads the message to 56 bytes of a block, adds its length in
 * bits and writes out the 20-byte digest (which first holds the length). */
void CPSi_sha1_result(Sha1Context *context, u8 *digest) {
    int used;
    u32 padding;

    char_from_long(digest, context->bitCount, 8U);
    used = (context->bitCount[1] >> 3) & 0x3F;
    if (used < 0x38) {
        padding = 0x38 - used;
    } else {
        padding = 0x78 - used;
    }
    CPSi_sha1_calc(context, gSha1Padding, padding);
    CPSi_sha1_calc(context, digest, 8U);
    char_from_long(digest, context, SHA1_DIGEST_SIZE);
}

/* Bytes that can be read now, after reading the next record if there is
 * none; -1 if nothing more will come. */
int CPSi_SslGetLength(CpsSocket *socket) {
    u8 *record;
    SslConnection *connection;

    connection = socket->ssl;
    if ((connection->record != 0) && (connection->recordReady != 0)) {

    } else {
        try_fill_record(socket);
    }
    record = connection->record;
    if ((record != 0) && (connection->recordReady != 0)) {
        return connection->recordEnd - connection->recordPosition;
    }
    if ((record == 0) && ((socket->state != CPS_STATE_ESTABLISHED) || (connection->state == SSL_STATE_ERROR))) {
        return -1;
    }
    return 0;
}

/* For random numbers: fills the block after 20 bytes of input with zeros and
 * writes out the state, without the length a real SHA-1 ends with. */
void CPSi_sha1_result_prng(Sha1Context *context, u8 *digest) {
    CPSi_sha1_calc(context, gSha1ZeroPadding, 0x2CU);
    char_from_long(digest, context, SHA1_DIGEST_SIZE);
}

/* Ends an MD5; as for SHA-1, but the digest has 16 bytes. */
void CPSi_md5_result(Md5Context *context, u8 *digest) {
    int used;
    u32 padding;

    md5_char_from_long(digest, context->bitCount, 8);
    used = (context->bitCount[0] >> 3) & 0x3F;
    if (used < 0x38) {
        padding = 0x38 - used;
    } else {
        padding = 0x78 - used;
    }
    CPSi_md5_calc(context, gMd5Padding, padding);
    CPSi_md5_calc(context, digest, 8U);
    md5_char_from_long(digest, context, MD5_DIGEST_SIZE);
}

/* Forgets all kept sessions. */
void CPSi_SslCleanup(void) {
    MI_CpuFill8(gSslSessionCache, 0, sizeof(gSslSessionCache));
}

/* Reads exactly `length` bytes from the TCP connection; -1 if it ends. */
int tcp_read_raw_nbytes(u8 *buffer, u32 length, CpsSocket *socket) {
    u32 count;
    u8 *data;

    do {
        data = CPSi_TcpReadRaw(&count, socket);
        if (count == 0) {
            return -1;
        }
        if (count > length) {
            count = length;
        }
        MI_CpuCopy8(data, buffer, count);
        CPSi_SocConsumeRaw(count, socket);
        length -= count;
        buffer = &buffer[count];
    } while ((s32)length > 0);
    return 0;
}
