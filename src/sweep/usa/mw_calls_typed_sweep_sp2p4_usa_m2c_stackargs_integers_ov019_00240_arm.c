/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawEditorOptionCaption ov019_021fe924_usa_m2c_stackargs_integers_sweep_sp2p4_boolean
#define DrawSceneMessage_021f884c target_021f884c
#define ReadRuleBits target_0202d690
#define ClampUnsigned_021e389c target_021e389c
#define FillTilemapSequence target_02009770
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
extern M2C_UNK target_021a0b0c;
u32 ReadRuleBits(s32, s32, s32);
u32 ClampUnsigned_021e389c(u32, u32, u32);
void FillTilemapSequence(void *, u32, s32, u16, u32, u32);
void DrawSceneMessage_021f884c(void *, s32, s32);

void DrawEditorOptionCaption(void *arg0, s32 arg1) {
    u32 outgoing_4;
    u32 outgoing_0;
    s32 temp_r0;
    s32 var_r2;
    s32 var_r4;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0x2B730);
    var_r4 = arg1 == 8;
    switch (temp_r0) {
    case 0xE:
        DrawSceneMessage_021f884c(arg0, M2C_FIELD(arg0, s32 *, 0x2B80C) + 0x1500CA, var_r4);
        break;
    case 0x1B:
        DrawSceneMessage_021f884c(arg0, M2C_FIELD(arg0, s32 *, 0x2B80C) + 0x1500BA, var_r4);
        break;
    case 0x1E:
        DrawSceneMessage_021f884c(arg0, M2C_FIELD(arg0, s32 *, 0x2B80C) + 0x1500AC, var_r4);
        break;
    case 0x1F:
        DrawSceneMessage_021f884c(arg0, M2C_FIELD(arg0, s32 *, 0x2B80C) + 0x150054, var_r4);
        break;
    case 0x31:
        DrawSceneMessage_021f884c(arg0, M2C_FIELD(arg0, s32 *, 0x2B80C) + 0x15005C, var_r4);
        break;
    case 0x3C:
        DrawSceneMessage_021f884c(arg0, M2C_FIELD(arg0, s32 *, 0x2B80C) + 0x150062, var_r4);
        break;
    case 0x3D:
        DrawSceneMessage_021f884c(arg0, M2C_FIELD(arg0, s32 *, 0x2B80C) + ((ClampUnsigned_021e389c(ReadRuleBits((M2C_FIELD(arg0, s32 *, 0x2B7EC) * 0xC) + (s32) (arg0 + 0x2B7A0), 4, 8), 0U, 7U) * 8) + 0x15006A), var_r4);
        break;
    case 0x3E:
        DrawSceneMessage_021f884c(arg0, M2C_FIELD(arg0, s32 *, 0x2B80C) + 0x150041, var_r4);
        break;
    }
    outgoing_0 = 0x18;
    if (var_r4 != 0) {
        var_r2 = 0x11;
    } else {
        var_r2 = 0xF;
    }
    outgoing_4 = 6;
    FillTilemapSequence(&target_021a0b0c, 4U, var_r2, 0xD231U, outgoing_0, outgoing_4);
}

