typedef unsigned short u16;
typedef unsigned int u32;
extern "C" void main_0209561c_usa_CpuFill8(void *dest, u32 data, u32 size) {
    u32 d = (u32)dest;
    if (size == 0) return;
    if (d & 1) {
        u16 *h = (u16 *)(d - 1);
        *h = (u16)((*h & 0xff) | (data << 8));
        d++;
        if (--size == 0) return;
    }
    if (size >= 2) {
        u32 n;
        data |= data << 8;
        if (d & 2) {
            *(u16 *)d = (u16)data;
            d += 2;
            size -= 2;
            if (size == 0) return;
        }
        data |= data << 16;
        n = size & ~3u;
        if (n != 0) {
            u32 end = d + n;
            size -= n;
            do {
                *(u32 *)d = data;
                d += 4;
            } while (d < end);
        }
        if (size & 2) {
            *(u16 *)d = (u16)data;
            d += 2;
        }
    }
    if (size & 1) {
        *(u16 *)d = (u16)((*(u16 *)d & 0xff00) | (data & 0xff));
    }
}
