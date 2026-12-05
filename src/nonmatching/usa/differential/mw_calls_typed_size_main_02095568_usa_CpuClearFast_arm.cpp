typedef unsigned int u32;
typedef int s32;
#define STORE8(p, d) do { u32 *w_ = (u32 *)(p); w_[0] = d; w_[1] = d; w_[2] = d; w_[3] = d; w_[4] = d; w_[5] = d; w_[6] = d; w_[7] = d; } while (0)
extern "C" void main_02095568_usa_CpuClearFast(u32 data, void *dest, u32 size) {
    s32 p = (s32)dest;
    s32 end = p + (s32)size;
    s32 blocks = p + (s32)((size >> 5) << 5);
    while (p < blocks) {
        STORE8(p, data);
        p += 32;
    }
    while (p < end) {
        *(u32 *)p = data;
        p += 4;
    }
}
