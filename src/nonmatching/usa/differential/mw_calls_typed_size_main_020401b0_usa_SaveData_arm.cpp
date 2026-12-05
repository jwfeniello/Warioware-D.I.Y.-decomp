typedef unsigned char u8;
typedef int s32;
typedef unsigned int u32;

#define F(p, t, o) (*(t *)((u8 *)(p) + (o)))

extern "C" {
extern u32 target_021a2d24[];
extern u8 target_021cad24[];
void target_020955c4(const void *src, void *dst, u32 size);
}

extern "C" void main_020401b0_usa_SaveData(u8 *self)
{
    u32 *src = F(self, u32 *, 0x99e0);
    u32 *dst = target_021a2d24;
    for (u32 i = 0; i < 0xc00; i++) {
        if (*src++ != *dst++) {
            target_021cad24[0xb08] = 1;
        }
    }
    target_020955c4(F(self, u32 *, 0x99e0), target_021a2d24, 0x3000);
}
