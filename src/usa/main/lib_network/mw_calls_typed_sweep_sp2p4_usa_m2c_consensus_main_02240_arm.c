/* GameSpy common: big numbers from bytes. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gsLargeIntSetFromMemoryStream main_02053140_usa_m2c_consensus_sweep_sp2p4_byte
#define gsLargeIntReverseBytes target_020530fc
#define memcpy target_020a8c44
/* NAMES END */
#include "wwdiy/gamespy.h"

int gsLargeIntReverseBytes(GSLargeInt *number);
void memcpy(void *destination, const void *source, unsigned int size);

/* Reads a big number of size bytes, the highest byte first. The bytes go to
 * the end of the last word they need, so that reversing them all gives the
 * words. */
int gsLargeIntSetFromMemoryStream(GSLargeInt *number, const unsigned char *bytes,
                                  unsigned int size)
{
    number->data[0] = 0;
    memcpy((unsigned char *)number->data + ((4 - (size & 3)) & 3), bytes, size);
    number->length = (size + 3) >> 2;
    return gsLargeIntReverseBytes(number);
}
