/* SSL: RC4. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CPSi_rc4_init main_02083bc4_usa_Rc4Init
/* NAMES END */
#include "wwdiy/net_stack.h"

/* Key setup of the cipher. Draft: not retail's code. */
extern "C" void CPSi_rc4_init(Rc4Context *context, const u8 *key, int keyLength)
{
    u8 *table;
    int i;
    int j;
    int keyIndex;

    context->x = 0;
    context->y = 0;
    table = context->table;
    for (i = 0; i < 0x100; i++)
        table[i] = (u8)i;
    j = 0;
    keyIndex = 0;
    for (i = 0; i < 0x100; i++) {
        u8 value = table[i];
        j = (j + value + key[keyIndex]) & 0xff;
        keyIndex = (keyIndex + 1) & 0xff;
        if (keyIndex >= keyLength)
            keyIndex = 0;
        table[i] = table[j];
        table[j] = value;
    }
}
