/* GameSpy common: big numbers to bytes. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gsLargeIntWriteToMemoryStream main_02053184_usa_m2c_sweep_sp2p4_frame_104
#define memcpy target_020a8c44
#define gsLargeIntReverseBytes target_020530fc
/* NAMES END */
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
