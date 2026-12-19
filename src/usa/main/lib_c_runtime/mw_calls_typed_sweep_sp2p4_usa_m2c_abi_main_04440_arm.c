/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define __mbtowc_noconv main_020a8b64_usa_m2c_abi_sweep_sp2p4_natural
/* NAMES END */
#include "wwdiy/nitro_libs.h"

/* The first character of `text` as a wide one, each byte being one character.
 * Returns the number of bytes taken, 0 at the end of the text and -1 without
 * any bytes. */
int __mbtowc_noconv(u16 *wide, const u8 *text, u32 size) {
    if (text == NULL) {
        return 0;
    }
    if (size == 0) {
        return -1;
    }
    if (wide != NULL) {
        *wide = *text;
    }
    if ((s8)*text == 0) {
        return 0;
    }
    return 1;
}
