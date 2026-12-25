/* Stand-alone RC4. */
#include "wwdiy/net_stack.h"

#define RC4_MAX_KEY_LENGTH 16

/* Key setup; only the first 16 bytes of the key count. Built with an older
 * compiler than the rest of the program (1.2 instead of 2.0). */
void CRYPTO_RC4Init(CryptoRc4Context *context, const u8 *key, u32 length)
{
    int i;
    u8 *table;
    u8 keyIndex;
    u8 j;
    u8 value;

    if (length > RC4_MAX_KEY_LENGTH)
        length = RC4_MAX_KEY_LENGTH;
    context->x = 0;
    context->y = 0;
    table = context->table;
    i = 0;
    for (; i < 256; i++)
        table[i] = i;
    j = 0;
    keyIndex = 0;
    for (i = 0; i < 256; i++) {
        value = table[i];
        j += value + key[keyIndex];
        if (++keyIndex == (u8)length)
            keyIndex = 0;
        table[i] = table[j];
        table[j] = value;
    }
}
