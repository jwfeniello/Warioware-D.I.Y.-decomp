/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define double2hex main_020a98e4_usa_DoubleToHexString
#define __num2dec target_020b0ed0
#define fabs target_020afb18
#define long2str target_020a939c
#define str_0x0p0 target_020c8330
#define str_INF target_020c8338
#define str_inf target_020c8340
#define gTextInfUpper target_020c8348
#define gTextInfLower target_020c834c
#define str_NAN_020c8350 target_020c8350
#define str_nan target_020c8358
#define gTextNanUpper target_020c8360
#define gTextNanLower target_020c8364
/* NAMES END */
#include "wwdiy/nitro_libs.h"

/* One % format of printf. */
struct PrintFormat {
    u8 justification;
    u8 sign;                       /* PRINT_SIGN_* */
    u8 precisionGiven;
    u8 alternate;                  /* '#' */
    u8 argument;                   /* size of the argument */
    u8 conversion;                 /* the letter */
    int width;
    int precision;
};
enum { PRINT_SIGN_MINUS, PRINT_SIGN_ALWAYS, PRINT_SIGN_SPACE };

struct DecimalForm {
    char style;
    short digits;
};

struct DecimalNumber {
    signed char negative;
    char unused;
    short exponent;
    u8 length;
    u8 text[36];                   /* the digits, "I" for infinity or "N" for no number */
};

extern "C" {
void __num2dec(DecimalForm *form, double value, DecimalNumber *number);
double fabs(double value);
char *long2str(long value, char *end, PrintFormat format);
extern const char str_0x0p0[];
extern const char str_INF[];       /* "-INF" */
extern const char str_inf[];       /* "-inf" */
extern const char gTextInfUpper[]; /* "INF" */
extern const char gTextInfLower[]; /* "inf" */
extern const char str_NAN_020c8350[]; /* "-NAN" */
extern const char str_nan[];       /* "-nan" */
extern const char gTextNanUpper[]; /* "NAN" */
extern const char gTextNanLower[]; /* "nan" */
}

#define BUFFER_PRECISION 509
#define USE_TEXT(string, size) { text = string; length = size; goto copy; }

/* printf's %a and %A: writes a double in hexadecimal, as 0x1.8p+3, backwards
 * from `end`, and returns the start of the text; NULL for a precision that
 * does not fit. The lengths include the 0 at the end. */
extern "C" char *double2hex(double value, char *end, PrintFormat format) {
    if (format.precision > BUFFER_PRECISION)
        return 0;
    DecimalForm form;
    DecimalNumber number;
    const char *text;
    int length;
    form.style = 0;
    form.digits = 32;
    __num2dec(&form, value, &number);
    if (fabs(value) == 0.0)
        USE_TEXT(str_0x0p0, 6)
    if (number.text[0] == 'I') {
        if (number.negative) {
            if (format.conversion == 'A')
                USE_TEXT(str_INF, 5)
            USE_TEXT(str_inf, 5)
        }
        if (format.conversion == 'A')
            USE_TEXT(gTextInfUpper, 4)
        USE_TEXT(gTextInfLower, 4)
    }
    if (number.text[0] == 'N') {
        if (number.negative) {
            if (format.conversion == 'A')
                USE_TEXT(str_NAN_020c8350, 5)
            USE_TEXT(str_nan, 5)
        }
        if (format.conversion == 'A')
            USE_TEXT(gTextNanUpper, 4)
        USE_TEXT(gTextNanLower, 4)
    }
    {
        PrintFormat exponentFormat;
        exponentFormat.justification = 1;
        exponentFormat.sign = PRINT_SIGN_ALWAYS;
        exponentFormat.precisionGiven = 0;
        exponentFormat.alternate = 0;
        exponentFormat.argument = 0;
        exponentFormat.width = 0;
        exponentFormat.precision = 1;
        exponentFormat.conversion = 'd';
        /* the highest byte first */
        u8 *bytes = (u8 *)&value;
        for (int i = 0; i < 4; i++) {
            u8 swapped = bytes[i];
            bytes[i] = bytes[7 - i];
            bytes[7 - i] = swapped;
        }
        long exponent = (((bytes[1] << 17) | (bytes[0] << 25)) >> 21) & 0x7ff;
        char *position = long2str(exponent - 0x3ff, end, exponentFormat);
        *--position = format.conversion == 'a' ? 'p' : 'P';
        /* the digits of the fraction, from the last one; bit 12 is its first */
        int bit = format.precision * 4 + 11;
        for (int digitsLeft = format.precision; digitsLeft >= 1; digitsLeft--) {
            char character;
            if (bit < 64) {
                int shift = 7 - (bit & 7);
                int digit = (u8)(bytes[bit >> 3] >> shift);
                if ((bit & ~7) != ((bit - 4) & ~7))
                    digit = (u8)(digit | ((bytes[(bit >> 3) - 1] << 8) >> shift));
                digit &= 0xf;
                if (digit < 10)
                    character = digit + '0';
                else if (format.conversion == 'a')
                    character = digit + ('a' - 10);
                else
                    character = digit + ('A' - 10);
            } else {
                character = '0';
            }
            *--position = character;
            bit -= 4;
        }
        if (format.precision != 0 || format.alternate != 0)
            *--position = '.';
        *--position = '1';
        *--position = format.conversion == 'a' ? 'x' : 'X';
        *--position = '0';
        if (number.negative) {
            *--position = '-';
        } else if (format.sign == PRINT_SIGN_ALWAYS) {
            *--position = '+';
        } else if (format.sign == PRINT_SIGN_SPACE) {
            *--position = ' ';
        }
        return position;
    }
copy:
    char *start = end - length;
    for (int i = 0; i < length; i++)
        start[i] = text[i];
    return start;
}
