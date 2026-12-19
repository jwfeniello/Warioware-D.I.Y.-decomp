/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetUtf8SequenceLength main_020011ec_usa_m2c_abi_sweep_sp2p4_natural
/* NAMES END */
/* The length in bytes of the UTF-8 character at `text`, from its first byte;
 * 0 at the end of the text. */
int GetUtf8SequenceLength(unsigned char *text) {
    unsigned char lead;

    if (text == 0) {
        return 0;
    }
    lead = *text;
    if (lead == 0) {
        return 0;
    }
    if ((unsigned)lead <= 0x7F) {
        return 1;
    }
    if ((unsigned)lead <= 0xDF) {
        return 2;
    }
    if ((unsigned)lead <= 0xEF) {
        return 3;
    }
    if ((unsigned)lead <= 0xF7) {
        return 4;
    }
    if ((unsigned)lead <= 0xFB) {
        return 5;
    }
    return 6;
}
