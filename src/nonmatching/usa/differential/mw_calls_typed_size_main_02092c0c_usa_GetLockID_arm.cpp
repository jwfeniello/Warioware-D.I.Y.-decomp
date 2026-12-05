typedef unsigned int u32;
typedef int s32;
#define CLZ(out, val) do { u32 v_ = (val); out = 0; if (v_ == 0) out = 32; else while (!(v_ & 0x80000000u)) { v_ <<= 1; out++; } } while (0)
extern "C" s32 main_02092c0c_usa_GetLockID(void) {
    volatile u32 *p = (volatile u32 *)0x027fffb0;
    u32 n;
    s32 ret;
    CLZ(n, *p);
    if (n != 32) {
        ret = 0x40 + n;
    } else {
        p++;
        CLZ(n, *p);
        if (n == 32) return -3;
        ret = 0x60 + n;
    }
    *p &= ~(0x80000000u >> n);
    return ret;
}
