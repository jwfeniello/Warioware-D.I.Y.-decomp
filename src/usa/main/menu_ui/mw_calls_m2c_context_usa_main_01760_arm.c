/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsDakutenCharacter main_0203ceb8_usa_context
#define IsHandakutenCharacter main_0203cedc_usa_context
#define IsEmptyKeyboardCell main_0203ce38_usa_context
/* NAMES END */
/* The two Japanese voicing marks, in UTF-8: the keyboard joins them to the
 * character before (ConvertMessageCharacter). The first argument of these
 * functions is the keyboard, unused. */

/* U+309B, the dakuten key. */
int IsDakutenCharacter(void *keyboard, int character) {
    unsigned char *bytes = (unsigned char *)character;

    if ((bytes[0] == 0xE3) && (bytes[1] == 0x82) && (bytes[2] == 0x9B)) {
        return 1;
    }
    return 0;
}

/* U+309C, the handakuten key. */
int IsHandakutenCharacter(void *keyboard, int character) {
    unsigned char *bytes = (unsigned char *)character;

    if ((bytes[0] == 0xE3) && (bytes[1] == 0x82) && (bytes[2] == 0x9C)) {
        return 1;
    }
    return 0;
}

/* An empty text cell: three zero bytes. */
int IsEmptyKeyboardCell(void *keyboard, int character) {
    unsigned char *bytes = (unsigned char *)character;

    if ((bytes[0] == 0) && (bytes[1] == 0) && (bytes[2] == 0)) {
        return 1;
    }
    return 0;
}
