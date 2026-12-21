/* GameSpy serverbrowsing: the cipher of the server list. */
#include "wwdiy/net_stack.h"

extern unsigned char GOADecryptByte();

/* Decrypts a buffer in place. */
void GOADecrypt(void *state, u8 *data, int length) {
    int i;

    for (i = 0; i < length; ++i)
        data[i] = GOADecryptByte(state, data[i]);
}
