/* GameSpy qr2: the answer to the master server's challenge. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define compute_challenge_response main_020716f4_usa_m2c_consensus_composed
#define strlen target_020ab40c
#define gs_encode target_020714bc
#define gs_encrypt target_02071580
#define strcpy target_020ab428
/* NAMES END */
#include "wwdiy/net_stack.h"

int strlen();
void gs_encode();
void gs_encrypt();
void strcpy();

#define QR2_CHALLENGE_LIMIT 65

/* Encrypts the challenge with the game's secret key and adds the result, as
 * text, to the packet. Ignores a challenge that is too long or not a string. */
void compute_challenge_response(Qr2Record *record, Qr2Buffer *buffer, u8 *challenge, int length) {
    struct {
        int text;
        u8 rest[64];
    } encrypted;

    if (length < 1) {
        return;
    }
    if (length > QR2_CHALLENGE_LIMIT) {
        return;
    }
    if ((s8)challenge[length - 1] != 0) {
        return;
    }
    strcpy(&encrypted.text, challenge);
    gs_encrypt(record->secretKey, strlen(record->secretKey), &encrypted.text, length - 1);
    gs_encode(&encrypted.text, length - 1, &buffer->data[buffer->length]);
    buffer->length = buffer->length + (strlen(&buffer->data[buffer->length]) + 1);
}
