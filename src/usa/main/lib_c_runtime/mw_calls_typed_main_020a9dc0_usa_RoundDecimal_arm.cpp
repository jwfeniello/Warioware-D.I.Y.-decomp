/* A number as decimal digits: 0.d1d2d3... times a power of ten. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define round_decimal main_020a9dc0_usa_RoundDecimal
/* NAMES END */
struct Decimal {
    signed char sign;              /* 0x00 */
    signed char unused;
    short exponent;                /* 0x02 */
    unsigned char length;          /* 0x04 */
    signed char digits[36];        /* 0x05 as characters */
};

/* Rounds to `digits` digits. A 5 at the end is rounded to the even digit if
 * nothing but zeros follows. Zeros at the end are dropped. */
extern "C" void round_decimal(Decimal *number, int digits) {
    if (digits < 0) {
    zero:
        number->exponent = 0;
        number->length = 1;
        number->digits[0] = '0';
        return;
    }
    int length = number->length;
    if (digits >= length) {
        return;
    }
    signed char *start = number->digits;
    signed char *position = start + digits + 1;
    signed char digit = *--position - '0';
    int carry;
    if (digit == 5) {
        signed char *last = start + length;
        do {
            --last;
        } while (last > position && *last == '0');
        carry = (last == position) ? (position[-1] & 1) : 1;
    } else {
        carry = digit > 5;
    }
    while (digits) {
        digit = *--position - '0' + carry;
        carry = digit > 9;
        if (carry || digit == 0) {
            --digits;
        } else {
            *position = digit + '0';
            break;
        }
    }
    if (carry) {
        ++number->exponent;
        number->length = 1;
        number->digits[0] = '1';
        return;
    }
    if (!digits) {
        goto zero;
    }
    number->length = digits;
}
