typedef unsigned int u32;
typedef int s32;
extern "C" void main_02095540_usa_CpuCopy32(const void *src, void *dest, u32 size) {
    const u32 *s = (const u32 *)src;
    s32 p = (s32)dest;
    s32 end = p + (s32)size;
    while (p < end) {
        *(u32 *)p = *s++;
        p += 4;
    }
}
