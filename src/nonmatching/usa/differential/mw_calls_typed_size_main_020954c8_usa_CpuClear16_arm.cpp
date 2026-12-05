typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
extern "C" void main_020954c8_usa_CpuClear16(u16 data, void *dest, s32 size) {
    s32 i;
    for (i = 0; i < size; i += 2) {
        *(u16 *)((char *)dest + i) = data;
    }
}
