typedef unsigned char u8;
typedef unsigned int u32;

// LZ77/LZ11 decompression writing bytes one at a time (retail uses SWPB).
extern "C" void main_02095860_usa_UncompressLZ(const u8 *src, u8 *dst) {
    u32 header = *(const u32 *)src;
    src += 4;
    int remaining = (int)(header >> 8);
    int ext = (header & 0xf) != 0;
    while (remaining > 0) {
        u32 flags = *src++;
        for (int i = 8; --i >= 0;) {
            if (!(flags & 0x80)) {
                *dst++ = *src++;
                remaining--;
            } else {
                u32 b = src[0];
                int len;
                if (!ext) {
                    len = 3 + (b >> 4);
                } else if (b & 0xe0) {
                    len = 1 + (b >> 4);
                } else {
                    src++;
                    int base = (b & 0xf) << 4;
                    if (b & 0x10) {
                        base = (base << 8) + (src[0] << 4) + 0x100;
                        src++;
                    }
                    base += 0x11;
                    b = src[0];
                    len = base + (b >> 4);
                }
                src++;
                int disp = (((b & 0xf) << 8) | *src++) + 1;
                remaining -= len;
                do {
                    *dst = dst[-disp];
                    dst++;
                } while (--len > 0);
            }
            if (remaining <= 0)
                break;
            flags <<= 1;
        }
    }
}
