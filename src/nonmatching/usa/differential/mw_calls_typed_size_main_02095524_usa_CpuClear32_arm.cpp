typedef unsigned int u32;
typedef int s32;
extern "C" void main_02095524_usa_CpuClear32(u32 data, void *dest, u32 size) {
    s32 p = (s32)dest;
    s32 end = p + (s32)size;
    while (p < end) {
        *(u32 *)p = data;
        p += 4;
    }
}
