/* GameSpy common: big numbers from bytes. */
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
