/* Stand-alone RC4. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CRYPTO_RC4Init main_020780d0_usa_CRYPT_RC4Init
/* NAMES END */
#include "wwdiy/net_stack.h"

#define RC4_MAX_KEY_LENGTH 16

/* Key setup; only the first 16 bytes of the key count. Draft: the loops do
 * not match retail yet. */
extern "C" void CRYPTO_RC4Init(CryptoRc4Context *context, const u8 *key, u8 length)
{
    context->x = 0;
    context->y = 0;
    if (length > RC4_MAX_KEY_LENGTH)
        length = RC4_MAX_KEY_LENGTH;
    u8 *table = context->table;
    for (int i = 0; i < 256; i++)
        table[i] = (u8)i;
    u8 keyIndex = 0, j = 0;
    for (int i = 0; i < 256; i++) {
        u8 value = table[i];
        j += (value + key[keyIndex]);
        table[i] = table[j];
        table[j] = value;
        if (++keyIndex == (u8)length)
            keyIndex = 0;
    }
}
