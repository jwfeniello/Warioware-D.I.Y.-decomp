/* SSL: RC4. */
#include "wwdiy/net_stack.h"

/* Key setup of the cipher. */
void CPSi_rc4_init(Rc4Context *context, const u8 *key, int keyLength)
{
    u8 *table;
    int i;
    int j;
    int keyIndex;
    u8 value;

    context->x = 0;
    context->y = 0;
    table = context->table;
    for (i = 0; i < 0x100; i++)
        table[i] = i;
    keyIndex = 0;
    j = 0;
    for (i = 0; i < 0x100; i++) {
        value = table[i];
        j = (j + (value + key[keyIndex])) & 0xff;
        table[i] = table[j];
        table[j] = value;
        keyIndex = (keyIndex + 1) & 0xff;
        if (keyIndex >= keyLength)
            keyIndex = 0;
    }
}
