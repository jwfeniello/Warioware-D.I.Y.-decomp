/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ProcessTransferStateTable ov005_021efea0_usa_PackTransferCharacterIndices_v0
/* NAMES END */
typedef unsigned char u8;

extern "C" void ProcessTransferStateTable(u8 *s, short *data) {
    short *table = *(short **)(s + 0x2528);
    unsigned size = *(volatile unsigned *)(s + 0x252c);
    int done = 0;
    for (unsigned i = 0; i < 8; i += 2) {
        short pair[2];
        pair[0] = data[i];
        pair[1] = data[i + 1];
        if (!done && pair[0]) {
            int j;
            unsigned k;
            unsigned indices[2];
            for (j = 0; j < 2; j++) {
                if (!pair[j])
                    indices[j] = 0;
                else {
                    k = 0;
                    for (; k < size / 2; k++) {
                        if (pair[j] == table[k])
                            break;
                    }
                    indices[j] = k + 1;
                }
            }
            ((unsigned *)data)[i / 2] = (indices[0] << 16) | indices[1];
        } else {
            ((unsigned *)data)[i / 2] = 0;
            done = 1;
        }
    }
}
