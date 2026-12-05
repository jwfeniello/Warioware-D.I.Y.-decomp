typedef unsigned short u16;
typedef unsigned int u32;
extern "C" void main_020956d8_usa_CpuCopy8(const void *src, void *dest, u32 size) {
    u32 s = (u32)src;
    u32 d = (u32)dest;
    u32 x;
    if (size == 0) return;
    if (d & 1) {
        u32 lo = *(u16 *)(d - 1) & 0xff;
        u32 hi;
        if (s & 1) hi = *(u16 *)(s - 1) >> 8;
        else hi = *(u16 *)s;
        *(u16 *)(d - 1) = (u16)(lo | (hi << 8));
        s++;
        d++;
        if (--size == 0) return;
    }
    x = d ^ s;
    if (x & 1) {
        u32 carry;
        s &= ~1u;
        carry = *(u16 *)s >> 8;
        s += 2;
        while (size >= 2) {
            u32 v;
            size -= 2;
            v = carry | ((u32)*(u16 *)s << 8);
            s += 2;
            *(u16 *)d = (u16)v;
            d += 2;
            carry = v >> 16;
        }
        if (size & 1) {
            *(u16 *)d = (u16)((*(u16 *)d & 0xff00) | carry);
        }
        return;
    }
    if (x & 2) {
        u32 n = size & ~1u;
        if (n != 0) {
            u32 end = d + n;
            size -= n;
            do {
                *(u16 *)d = *(u16 *)s;
                s += 2;
                d += 2;
            } while (d < end);
        }
    } else if (size >= 2) {
        u32 n;
        if (d & 2) {
            *(u16 *)d = *(u16 *)s;
            s += 2;
            d += 2;
            size -= 2;
            if (size == 0) return;
        }
        n = size & ~3u;
        if (n != 0) {
            u32 end = d + n;
            size -= n;
            do {
                *(u32 *)d = *(u32 *)s;
                s += 4;
                d += 4;
            } while (d < end);
        }
        if (size & 2) {
            *(u16 *)d = *(u16 *)s;
            s += 2;
            d += 2;
        }
    }
    if (size & 1) {
        *(u16 *)d = (u16)((*(u16 *)d & 0xff00) | (*(u16 *)s & 0xff));
    }
}
