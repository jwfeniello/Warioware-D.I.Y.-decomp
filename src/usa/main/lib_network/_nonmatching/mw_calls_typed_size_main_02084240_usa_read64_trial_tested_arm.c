/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned long long u64;

u64 main_02084240_usa_read64(const u16 *p) {
    u32 a = *p--;
    u32 b = *p--;
    u32 c = *p--;
    u32 d = *p--;
    return ((u64)(b | (a << 16)) << 32) | (d | (c << 16));
}