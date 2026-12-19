/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FormatDecimalWidth ov030_0224a764_usa_FormatDecimalWidth
#define FormatDecimalWidth_data_0224f13c target_0224f13c
/* NAMES END */
typedef unsigned char u8;
typedef unsigned long long u64;

extern "C" {
extern u64 FormatDecimalWidth_data_0224f13c[];
}

extern "C" int FormatDecimalWidth(char *out, u64 n, int width)
{
    int i;
    int size = 0;
    if (n >= 100000000000000000ULL)
        return -1;
    int started;
    i = 0;
    started = 0;
    for (; i < 16; i++) {
        u64 place = FormatDecimalWidth_data_0224f13c[i];
        if (n >= place) {
            unsigned digit = n / place;
            n -= digit * place;
            out[size] = digit + '0';
            started = 1;
            ++size;
        } else if (started || 17 - i <= width) {
            out[size] = '0';
            ++size;
        }
    }
    out[size] = n + '0';
    return size + 1;
}
