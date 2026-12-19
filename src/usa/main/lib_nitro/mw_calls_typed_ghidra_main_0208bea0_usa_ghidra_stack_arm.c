/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NNSi_G2dSplitChar1Byte main_0208bea0_usa_ghidra_stack
/* NAMES END */
#include "wwdiy/nitro_libs.h"

/* Text reader: takes the next character of a one-byte encoding. */
u8 NNSi_G2dSplitChar1Byte(const u8 **text) {
    u8 character = **text;

    *text += 1;
    return character;
}
