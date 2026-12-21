/* GameSpy common: big numbers to bytes. */
#include "wwdiy/gamespy.h"

void memcpy(void *destination, const void *source, unsigned int size);
int gsLargeIntReverseBytes(GSLargeInt *number);

/* Writes a big number as bytes, the highest first. */
int gsLargeIntWriteToMemoryStream(const GSLargeInt *number, unsigned char *bytes)
{
    GSLargeInt reversed;

    memcpy(&reversed, number, sizeof(GSLargeInt));
    gsLargeIntReverseBytes(&reversed);
    memcpy(bytes, reversed.data, reversed.length * 4);
    return 1;
}
