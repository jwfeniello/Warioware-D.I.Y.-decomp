/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneComponentAnimation ov004_021deccc_usa_Function
#define _s32_div_f target_020b3f68
#define FX_SinCosTable_ target_020ba9c0
#define SetWidgetSpritePriority target_0200a90c
#define AdvanceComponentTimeIfActive target_0200df2c
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;

extern "C" s16 FX_SinCosTable_[];
extern "C" s32 _s32_div_f(s32 a, s32 b);
extern "C" void SetWidgetSpritePriority(void *p);
extern "C" void AdvanceComponentTimeIfActive(void *p, s32 arg);

#define F32(o) (*(s32 *)(p + (o)))
#define F16(o) (*(u16 *)(p + (o)))

extern "C" void UpdateSceneComponentAnimation(u8 *p, s32 arg)
{
    s32 cur = F32(0x170);
    if (cur > 0) {
        s32 d = F32(0x174) - cur;
        s32 s = FX_SinCosTable_[((u16)d >> 4) * 2];
        u16 q = (u16)(_s32_div_f(d, 0xffff) + 1);
        u16 v;
        if (s < 0) {
            v = _s32_div_f(s, q) + 0xffff;
        } else {
            v = _s32_div_f(s, q);
        }
        F16(0xdc) = (u16)v;
        s32 t = F32(0x170) - _s32_div_f(F16(0x178), q + 1);
        F32(0x170) = t;
        if (t <= 0) {
            F16(0xdc) = 0;
            F32(0x170) = 0;
        }
    }
    SetWidgetSpritePriority(p + 0xc8);
    AdvanceComponentTimeIfActive(p, arg);
}
