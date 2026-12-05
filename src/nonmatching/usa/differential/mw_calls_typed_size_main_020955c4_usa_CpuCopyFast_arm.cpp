typedef unsigned int u32;
typedef int s32;
#define COPY8(d, s) do { u32 *w_ = (u32 *)(d); w_[0] = (s)[0]; w_[1] = (s)[1]; w_[2] = (s)[2]; w_[3] = (s)[3]; w_[4] = (s)[4]; w_[5] = (s)[5]; w_[6] = (s)[6]; w_[7] = (s)[7]; } while (0)
extern "C" void main_020955c4_usa_CpuCopyFast(const void *src, void *dest, u32 size) {
    const u32 *s = (const u32 *)src;
    s32 p = (s32)dest;
    s32 end = p + (s32)size;
    s32 blocks = p + (s32)((size >> 5) << 5);
    while (p < blocks) {
        COPY8(p, s);
        s += 8;
        p += 32;
    }
    while (p < end) {
        *(u32 *)p = *s++;
        p += 4;
    }
}
