typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;
typedef unsigned int u32;

extern "C" s16 target_020ba9c0[];
extern "C" s32 target_020b3f68(s32 a, s32 b);
extern "C" void target_0200a90c(void *p);
extern "C" void target_0200df2c(void *p, s32 arg);

#define F32(o) (*(s32 *)(p + (o)))
#define F16(o) (*(u16 *)(p + (o)))

extern "C" void ov004_021deccc_usa_Function(u8 *p, s32 arg)
{
    s32 cur = F32(0x170);
    if (cur > 0) {
        s32 d = F32(0x174) - cur;
        s32 s = target_020ba9c0[((u16)d >> 4) * 2];
        u16 q = (u16)(target_020b3f68(d, 0xffff) + 1);
        u16 v;
        if (s < 0) {
            v = target_020b3f68(s, q) + 0xffff;
        } else {
            v = target_020b3f68(s, q);
        }
        F16(0xdc) = (u16)v;
        s32 t = F32(0x170) - target_020b3f68(F16(0x178), q + 1);
        F32(0x170) = t;
        if (t <= 0) {
            F16(0xdc) = 0;
            F32(0x170) = 0;
        }
    }
    target_0200a90c(p + 0xc8);
    target_0200df2c(p, arg);
}
