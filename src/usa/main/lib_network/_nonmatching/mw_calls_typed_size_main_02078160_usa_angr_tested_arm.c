/* Stand-alone RC4. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CRYPTO_RC4Encrypt main_02078160_usa_angr
/* NAMES END */
#include "wwdiy/net_stack.h"

/* Encrypts or decrypts `length` bytes of `in` to `out` and moves the context
 * on. Draft: not the retail code yet. */
u8 *CRYPTO_RC4Encrypt(CryptoRc4Context *context, const u8 *in, int length, u8 *out)
{
    u8 *table = context->table;
    u8 x = context->x + 1;
    u8 y = context->y;
    u8 valueX = table[x];
    while (--length >= 0) {
        u8 valueY;
        u8 data;
        u8 mask;
        y += valueX;
        valueY = table[y];
        data = *in++;
        table[x] = valueY;
        table[y] = valueX;
        mask = table[(u8)(valueX + valueY)];
        x++;
        valueX = table[x];
        *out++ = data ^ mask;
    }
    table[-4] = x - 1; /* context->x and y, from the table's address */
    table[-3] = y;
    return table;
}
