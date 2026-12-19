/* GameSpy serverbrowsing: the cipher of the server list. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GOADecrypt main_02072ca8_usa_typed
#define GOADecryptByte target_02072bdc
/* NAMES END */
#include "wwdiy/net_stack.h"

extern unsigned char GOADecryptByte();

/* Decrypts a buffer in place. */
void GOADecrypt(void *state, u8 *data, int length) {
    int i;

    for (i = 0; i < length; ++i)
        data[i] = GOADecryptByte(state, data[i]);
}
