/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned long long u64;

u64 main_0208422c_usa_read48(volatile const u16 *p) {
    u32 a = *p--;
    u32 b = *p--;
    u32 c = *p--;
    return ((u64)a << 32) | (c | (b << 16));
}