#include "wwdiy/nitro_libs.h"
#include "wwdiy/msl/string.h"

/* One % format of printf. */
typedef struct PrintFormat {
    u8 justification;              /* PRINT_JUSTIFY_* */
    u8 sign;                       /* PRINT_SIGN_* */
    u8 precisionGiven;
    u8 alternate;                  /* '#' */
    u8 argument;                   /* size of the argument */
    u8 conversion;                 /* the letter */
    int width;
    int precision;
} PrintFormat;
enum { PRINT_JUSTIFY_LEFT, PRINT_JUSTIFY_RIGHT };
enum { PRINT_SIGN_MINUS, PRINT_SIGN_ALWAYS, PRINT_SIGN_SPACE };

#define DECIMAL_DIGITS 32

typedef struct DecimalForm {
    char style;                    /* 0: a number of digits in all */
    short digits;
} DecimalForm;

typedef struct DecimalNumber {
    char negative;
    short exponent;
    u8 length;
    u8 text[DECIMAL_DIGITS];       /* the digits, "I" for infinity or "N" for no number */
    u8 unused;
} DecimalNumber;

void __num2dec(const DecimalForm *form, double value, DecimalNumber *number);
double fabs(double value);
char *long2str(long value, char *end, PrintFormat format);

#define BUFFER_PRECISION 509
#define EXPONENT_MASK 0x7ff
#define EXPONENT_BIAS 1023
#define BYTES(value) ((u8 *)&(value))

/* printf's %a and %A: writes a double in hexadecimal, as 0x1.8p+3, backwards
 * from `end`, and returns the start of the text; NULL for a precision that
 * does not fit. */
char *double2hex(double value, char *end, PrintFormat format)
{
    double original = value;       /* the bytes of `value` get reversed */
    char *position;
    u8 *bytes;
    u8 digit;
    char swapped;
    u32 high;
    long exponent;
    int digitsLeft;
    int bit;
    int i;
    char *reversed;
    DecimalForm form;
    PrintFormat exponentFormat;
    DecimalNumber number;

    if (format.precision > BUFFER_PRECISION)
        return 0;
    form.style = 0;
    form.digits = DECIMAL_DIGITS;
    __num2dec(&form, original, &number);
    if (fabs(value) == 0.0) {
        position = end - 6;
        strcpy(position, "0x0p0");
        return position;
    }
    if (number.text[0] == 'I') {
        if (number.negative) {
            position = end - 5;
            if (format.conversion == 'A')
                strcpy(position, "-INF");
            else
                strcpy(position, "-inf");
        } else {
            position = end - 4;
            if (format.conversion == 'A')
                strcpy(position, "INF");
            else
                strcpy(position, "inf");
        }
        return position;
    }
    if (number.text[0] == 'N') {
        if (number.negative) {
            position = end - 5;
            if (format.conversion == 'A')
                strcpy(position, "-NAN");
            else
                strcpy(position, "-nan");
        } else {
            position = end - 4;
            if (format.conversion == 'A')
                strcpy(position, "NAN");
            else
                strcpy(position, "nan");
        }
        return position;
    }

    exponentFormat.justification = PRINT_JUSTIFY_RIGHT;
    exponentFormat.sign = PRINT_SIGN_ALWAYS;
    exponentFormat.precisionGiven = 0;
    exponentFormat.alternate = 0;
    exponentFormat.argument = 0;
    exponentFormat.width = 0;
    exponentFormat.precision = 1;
    exponentFormat.conversion = 'd';

    /* The highest byte first. */
    reversed = (char *)&value;
    for (i = 0; i < 4; i++) {
        swapped = reversed[i];
        reversed[i] = reversed[7 - i];
        reversed[7 - i] = swapped;
    }
    high = (BYTES(value)[0] << 25) | (BYTES(value)[1] << 17);
    high = (high >> 21) & EXPONENT_MASK;
    exponent = high - EXPONENT_BIAS;
    position = long2str(exponent, end, exponentFormat);
    if (format.conversion == 'a')
        *--position = 'p';
    else
        *--position = 'P';

    /* The digits of the fraction, the last one first; bit 12 is its first. */
    bytes = (u8 *)&value;
    bit = format.precision * 4 + 11;
    for (digitsLeft = format.precision; digitsLeft >= 1; digitsLeft--) {
        if (bit < 64) {
            digit = bytes[bit >> 3] >> (7 - (bit & 7));
            if ((bit & ~7) != ((bit - 4) & ~7))
                digit |= (bytes[(bit >> 3) - 1] << 8) >> (7 - (bit & 7));
            digit &= 0xf;
            if (digit < 10)
                digit += '0';
            else if (format.conversion == 'a')
                digit += 'a' - 10;
            else
                digit += 'A' - 10;
        } else {
            digit = '0';
        }
        *--position = digit;
        bit -= 4;
    }
    if (format.precision != 0 || format.alternate)
        *--position = '.';
    *--position = '1';
    if (format.conversion == 'a')
        *--position = 'x';
    else
        *--position = 'X';
    *--position = '0';
    if (number.negative)
        *--position = '-';
    else if (format.sign == PRINT_SIGN_ALWAYS)
        *--position = '+';
    else if (format.sign == PRINT_SIGN_SPACE)
        *--position = ' ';
    return position;
}
