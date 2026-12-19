/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define __dorounddecup main_020b01ec_usa_angr
/* NAMES END */
/* A number as decimal digits: 0.d1d2d3... times a power of ten. Here the
 * digits are numbers, not characters. */
typedef struct DecimalNumber {
    char unused00[2];
    short exponent;                /* 0x02 */
    char length;                   /* 0x04 */
    unsigned char digits[1];       /* 0x05 */
} DecimalNumber;

/* Adds one to the last of the first `count` digits; 9 becomes 0 with a carry.
 * 999 becomes 100 and a higher exponent. */
void __dorounddecup(DecimalNumber *number, unsigned int count) {
    unsigned char *first = number->digits;
    unsigned char *digit = first + count - 1;

    for (;;) {
        if (*digit < 9) {
            *digit = *digit + 1;
            return;
        }
        if (digit == first) {
            *digit = 1;
            number->exponent++;
            return;
        }
        *digit-- = 0;
    }
}
