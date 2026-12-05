typedef unsigned int u32;
typedef int s32;

extern "C" void main_02000954_usa_Fill32(u32 value, u32 *dst, s32 size)
{
    s32 end = (s32)dst + size;
    while ((s32)dst < end) {
        *dst++ = value;
    }
}
