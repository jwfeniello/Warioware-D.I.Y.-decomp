/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawRuleSubtypeIconSprite ov019_021f75ac_usa_layout
#define ReadRuleBits target_0202d690
#define ClampUnsigned_021e389c target_021e389c
#define QueueCanvasToVramDmaCopy target_01ff87fc
#define ClearFlagAndRefresh_0200d49c target_0200d49c
#define AnimateEditorSlotControlMove target_021fd270
#define GetSpriteTileNumber target_0200aa84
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


M2C_UNK QueueCanvasToVramDmaCopy();
M2C_UNK ClearFlagAndRefresh_0200d49c();
M2C_UNK AnimateEditorSlotControlMove();
s32 GetSpriteTileNumber();
s32 ReadRuleBits();
u32 ClampUnsigned_021e389c();

void DrawRuleSubtypeIconSprite(void *arg0) {
    struct ObjectFields {
        u8 reserved_0[60892];
        u8 field_eddc;
        u8 reserved_eddd[117263];
        s32 field_2b7ec;
    };

    u32 temp_r5;

    if (ClampUnsigned_021e389c(ReadRuleBits((((struct ObjectFields *)arg0)->field_2b7ec * 0xC) + (arg0 + 0x2B7A0), 0, 4), 0, 7) != 1) {
        return;
    }
    temp_r5 = ClampUnsigned_021e389c(ReadRuleBits((((struct ObjectFields *)arg0)->field_2b7ec * 0xC) + (s32) (arg0 + 0x2B7A0), 4, 4), 0, 5);
    QueueCanvasToVramDmaCopy(arg0 + 0x2550, 0x28, (temp_r5 + 0x17) * 0x280, GetSpriteTileNumber(arg0 + 0xEE78) << 7, 0x280);
    AnimateEditorSlotControlMove(arg0, 0, 1);
    ClearFlagAndRefresh_0200d49c(arg0 + 0xEDD4);
    ((struct ObjectFields *)arg0)->field_eddc = (u8) ((((struct ObjectFields *)arg0)->field_eddc & ~1) | 1);
}

