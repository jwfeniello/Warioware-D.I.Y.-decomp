/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MATHi_CRC8Update main_020a6200_usa_body
#define MATHi_CRC32UpdateRev main_020a62fc_usa_body
/* NAMES END */
#include "wwdiy/nitro_libs.h"

/* Adds data to a checksum, one byte at a time by a table of 256 values. */

void MATHi_CRC8Update(const u8 *table, u8 *sum, const u8 *data, u32 size) {
    u8 value = *sum;
    u32 i;

    for (i = 0; i < size; i++) {
        value = table[(u8)(value ^ *data++)];
    }
    *sum = value;
}

/* For the form of CRC-32 that takes the lowest bit first. */
void MATHi_CRC32UpdateRev(const u32 *table, u32 *sum, const u8 *data, u32 size) {
    u32 value = *sum;
    u32 i;

    for (i = 0; i < size; i++) {
        value = table[(u8)(value ^ *data++)] ^ (value >> 8);
    }
    *sum = value;
}
