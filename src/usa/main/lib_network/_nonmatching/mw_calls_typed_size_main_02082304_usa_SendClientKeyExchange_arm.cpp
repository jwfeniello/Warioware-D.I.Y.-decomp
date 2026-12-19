/* SSL: sending the secret the keys are made of. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define send_client_key_exchange main_02082304_usa_SendClientKeyExchange
#define gCpsFree target_021cdb84
#define gCpsAlloc target_021cdb58
#define CPSi_big_from_char target_02084a50
#define CPSi_TcpWrite2Raw target_0207e57c
#define set_random target_02081e78
#define send_client_key_exchange_data_020ba8c0 target_020ba8c0
#define MI_CpuCopy8 target_020956d8
#define enter_computebound target_0207fe70
#define CPSi_big_power target_0208443c
#define exit_computebound target_0207febc
#define update_digest target_02081a2c
/* NAMES END */
#include "wwdiy/net_stack.h"

typedef u8 *(*AllocFunction)(u32);
typedef void (*FreeFunction)(void *);
extern "C" AllocFunction gCpsAlloc;
extern "C" FreeFunction gCpsFree;
extern "C" u8 send_client_key_exchange_data_020ba8c0[];
extern "C" void CPSi_TcpWrite2Raw(void *, u32, int, int, CpsSocket *);
extern "C" void set_random(u8 *, s32);
extern "C" void MI_CpuCopy8(void *, void *, u32);
extern "C" void CPSi_big_from_char(u16 *, void *, s32, s32);
extern "C" u32 enter_computebound(void);
extern "C" void CPSi_big_power(u16 *, u16 *, u16 *, s32, u16 *);
extern "C" void exit_computebound(u32);
extern "C" void update_digest(SslConnection *, u8 *, s32);

#define PREMASTER_SIZE 0x30

/* Makes a random premaster secret, encrypts it with the server's RSA key
 * (text: 0, 2, random bytes, 0, secret) and sends it. If the server asked for
 * a certificate it gets the alert "no certificate" first. Draft: not retail's
 * code. */
extern "C" void send_client_key_exchange(CpsSocket *socket)
{
    SslConnection *connection = socket->ssl;
    s32 keyLength;
    s32 digits;
    u8 *text;
    u16 *encrypted;
    u16 *number;
    u16 *exponent;
    u16 *modulus;
    u8 *record;
    u8 *out;
    u32 oldPriority;
    s32 i;

    if (connection->certificateRequested != 0)
        CPSi_TcpWrite2Raw(send_client_key_exchange_data_020ba8c0, 7, 0, 0, socket);
    connection->masterSecret[0] = 3;
    connection->masterSecret[1] = 0;
    set_random(connection->masterSecret + 2, PREMASTER_SIZE - 2);
    keyLength = connection->modulusLength;
    digits = (s32)((u32)keyLength << 1) / 2;
    text = gCpsAlloc(keyLength);
    if (text == 0) {
        connection->state = SSL_STATE_ERROR;
        return;
    }
    text[0] = 0;
    text[1] = 2;
    set_random(text + 2, keyLength - (PREMASTER_SIZE + 3));
    text[keyLength - (PREMASTER_SIZE + 1)] = 0;
    MI_CpuCopy8(connection, text + keyLength - PREMASTER_SIZE, PREMASTER_SIZE);
    encrypted = (u16 *)gCpsAlloc(digits << 3);
    if (encrypted == 0) {
        gCpsFree(text);
        connection->state = SSL_STATE_ERROR;
        return;
    }
    number = encrypted + digits;
    exponent = number + digits;
    modulus = exponent + digits;
    CPSi_big_from_char(number, text, keyLength, digits);
    CPSi_big_from_char(exponent, connection->exponent, connection->exponentLength, digits);
    CPSi_big_from_char(modulus, connection->modulus, keyLength, digits);
    oldPriority = enter_computebound();
    CPSi_big_power(encrypted, number, exponent, digits, modulus);
    exit_computebound(oldPriority);
    record = gCpsAlloc(keyLength + 0x49);
    if (record == 0) {
        gCpsFree(text);
        gCpsFree(encrypted);
        connection->state = SSL_STATE_ERROR;
        return;
    }
    record[0] = SSL_RECORD_HANDSHAKE;
    record[1] = 3;
    record[2] = 0;
    record[3] = (u8)((keyLength + 4) >> 8);
    record[4] = (u8)(keyLength + 4);
    record[5] = SSL_MSG_CLIENT_KEY_EXCHANGE;
    record[6] = (u8)(keyLength >> 16);
    record[7] = (u8)(keyLength >> 8);
    record[8] = (u8)keyLength;
    out = record + 9;
    if (keyLength & 1) {
        *out++ = (u8)encrypted[keyLength / 2];
    }
    for (i = keyLength / 2 - 1; i >= 0; i--) {
        *out++ = (u8)(encrypted[i] >> 8);
        *out++ = (u8)encrypted[i];
    }
    CPSi_TcpWrite2Raw(record, keyLength + 9, 0, 0, socket);
    update_digest(connection, record + SSL_HEADER_SIZE, keyLength + 4);
    gCpsFree(record);
    gCpsFree(encrypted);
    gCpsFree(text);
}
