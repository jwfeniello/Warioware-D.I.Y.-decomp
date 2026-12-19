/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ParseDateText ov005_021de888_usa_ParseTransferDate
#define StrToLongBase10 target_020ad0a4
/* NAMES END */
#pragma always_inline on
extern "C" int StrToLongBase10(const char *);

/* Copies n characters, a "0" for each that is no digit, and puts the end of
 * the string over the last one, which is the separator. */
static inline const char *ReadDigits(char *digits, const char *text, int n) {
    for (int i = 0; i < n; ++i, ++text) {
        char c = *text;
        int valid = 0;
        if (c >= '0')
            valid = c <= '9';
        digits[i] = valid ? c : '0';
    }
    digits[n - 1] = 0;
    return text;
}

/* Reads a date "2009-12-31" as the store's file names and lists give it.
 * Any of the results may be null. The unused two-byte arrays only reproduce
 * smaller constants CodeWarrior sorted ahead of m and d in this file's
 * .rodata; their copies are optimised away. */
extern "C" void ParseDateText(int *year, int *month, int *day, const char *text) {
    char y[5] = "0";
    char m[3] = "0";
    char d[3] = "0";
    char k0[2] = {86, 0};
    char k1[2] = {19, 0};
    char k2[2] = {22, 0};
    char k3[2] = {4, 0};
    char k4[2] = {0, 4};
    char k5[2] = {105, 0};
    char k6[2] = {3, 5};
    if (text) {
        text = ReadDigits(y, text, 5);
        text = ReadDigits(m, text, 3);
        text = ReadDigits(d, text, 3);
    }
    if (year)
        *year = StrToLongBase10(y);
    if (month)
        *month = StrToLongBase10(m);
    if (day)
        *day = StrToLongBase10(d);
}
