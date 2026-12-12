/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdatePreviewTempoAnimation ov013_021e1f64_usa_linear_guards
#define SetSpriteAnimationIndex target_0200aa2c
#define _s32_div_f target_020b3f68
#define ComputeRecordTempoValue target_02031e90
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef unsigned long long u64;

extern u32 ComputeRecordTempoValue(u32);
extern u64 _s32_div_f(u32, u32);
extern u8 target_021cb850[];
extern void SetSpriteAnimationIndex(u32, u32);

void UpdatePreviewTempoAnimation(void * arg0) {
    u32 value0;
    u32 result1;
    u32 value2;
    u8 value3;
    u64 result4;
    u64 result5;
    u64 result6;
    u64 result7;
    value0 = *(u32 *)(((u32)target_021cb850));
    result1 = ComputeRecordTempoValue((value0 + 0x100));
    value2 = *(u32 *)(((u32)target_021cb850));
    value3 = *(u8 *)((value2 + 0x102));
    if (((u32)(value3) == (u32)(0))) {
        SetSpriteAnimationIndex((((u32)arg0) + 0x75e0), 0xd4u);
        SetSpriteAnimationIndex((((u32)arg0) + 0x7750), 0xd4u);
        SetSpriteAnimationIndex((((u32)arg0) + 0x78c0), 0xd4u);
        return;
    }
    result4 = _s32_div_f(result1, 0x3cu);
    SetSpriteAnimationIndex((((u32)arg0) + 0x75e0), ((s32)(((((u32)result4) + 0xca) << 0x10u)) >> 0x10u));
    result5 = _s32_div_f(result1, 0x3cu);
    result6 = _s32_div_f(((u32)((u64)result5 >> 32)), 0xau);
    SetSpriteAnimationIndex((((u32)arg0) + 0x7750), ((s32)(((((u32)result6) + 0xca) << 0x10u)) >> 0x10u));
    result7 = _s32_div_f(((u32)((u64)result5 >> 32)), 0xau);
    SetSpriteAnimationIndex((((u32)arg0) + 0x78c0), ((s32)(((((u32)((u64)result7 >> 32)) + 0xca) << 0x10u)) >> 0x10u));
    return;
}

