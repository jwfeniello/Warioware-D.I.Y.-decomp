/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MemMove main_020a8c64_usa_memmove
/* NAMES END */
typedef unsigned char u8;

extern "C" void *MemMove(void *dest, const void *src, unsigned n) {
    if ((const unsigned char *)src >= (const unsigned char *)dest) {
        signed char *to = (signed char *)dest;
        const signed char *from = (const signed char *)src;
        if (n)
            do {
                *to++ = *from++;
            } while (--n);
    } else {
        const signed char *from = (const signed char *)src + n;
        signed char *to = (signed char *)dest + n;
        if (n)
            do {
                *--to = *--from;
            } while (--n);
    }
    return dest;
}
