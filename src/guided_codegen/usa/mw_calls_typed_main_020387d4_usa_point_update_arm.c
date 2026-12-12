/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HideTransferPromptControls main_020387d4_usa_point_update
#define SetControlVisibility target_0200ea20
#define GetTextMaxLineWidth target_0200b738
#define CountTextLines target_0200b788
#define SetSelectionPromptLayout target_02038880
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_020c1478;
extern s32 GetTextMaxLineWidth();
extern s32 CountTextLines();
extern s32 SetControlVisibility();
extern s32 SetSelectionPromptLayout();
extern s32 target_021a0a38;

void HideTransferPromptControls(s32 arg0) {
    M2C_UNK outgoing_4;
    M2C_UNK outgoing_0;
    s32 temp_r0_2;
    void *temp_r0;

    temp_r0 = M2C_FIELD(arg0, void **, 0x150);
    if (temp_r0 != NULL) {
        SetControlVisibility(temp_r0, 0);
    }
    SetControlVisibility(arg0 + 0x554, 0);
    SetControlVisibility(arg0 + 0x6C4, 0);
    SetControlVisibility(arg0 + 0x9A4, 0);
    SetControlVisibility(arg0 + 0x274, 0);
    SetControlVisibility(arg0 + 0x3E4, 0);
    SetControlVisibility(arg0 + 0xB14, 0);
    M2C_FIELD(arg0, s32 *, 0x1A8) = 0;
    {
        struct Point { s32 x, y; } point;
        point.x = M2C_FIELD(&target_020c1478, s32 *, 0x38);
        point.y = M2C_FIELD(&target_020c1478, s32 *, 0x3C) - 0x70;
        *(struct Point *)&(M2C_FIELD(arg0, s32 *, 0x1F8)) = point;
    }
}
