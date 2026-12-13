/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MemRChr main_020a8cf0_usa_MemRChr
/* NAMES END */
typedef unsigned char u8;
typedef unsigned int u32;

// memrchr: last occurrence of byte c in the first n bytes of s, or null.
extern "C" void *MemRChr(const void *s, int c, u32 n) {
    u8 ch = (u8)c;
    const u8 *p = (const u8 *)s + n;
    if (n != 0) {
        do {
            if (*--p == ch)
                return (void *)p;
        } while (--n);
    }
    return 0;
}
