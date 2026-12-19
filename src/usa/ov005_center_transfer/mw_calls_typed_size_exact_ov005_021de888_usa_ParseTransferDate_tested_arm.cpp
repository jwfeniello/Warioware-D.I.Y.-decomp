/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ParseTransferDate ov005_021de888_usa_ParseTransferDate
#define StrToLongBase10 target_020ad0a4
/* NAMES END */
#pragma always_inline on
extern "C" int StrToLongBase10(const char *);

static inline const char *ReadDigits(char *dst, const char *src, int n) {
    for (int i = 0; i < n; ++i, ++src) {
        char c = *src;
        int valid = 0;
        if (c >= 48)
            valid = c <= 57;
        dst[i] = valid ? c : 48;
    }
    dst[n - 1] = 0;
    return src;
}

/* The unused two-byte arrays only reproduce smaller constants CodeWarrior sorted ahead of
   m and d in this file's .rodata; their copies are optimised away. */
extern "C" void ParseTransferDate(int *year, int *month, int *day, const char *src) {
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
    if (src) {
        src = ReadDigits(y, src, 5);
        src = ReadDigits(m, src, 3);
        src = ReadDigits(d, src, 3);
    }
    if (year)
        *year = StrToLongBase10(y);
    if (month)
        *month = StrToLongBase10(m);
    if (day)
        *day = StrToLongBase10(d);
}
