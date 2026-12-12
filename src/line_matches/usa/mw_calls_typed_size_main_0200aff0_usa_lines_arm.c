/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadSceneCharResource main_0200aff0_usa_lines
#define FreeHeapLocked target_0200274c
#define NNS_G2dLoadImage1DMapping target_02089710
#define FindBlockCHARAndInit target_020884bc
#define InitThreeSlotsInvalid target_020896ec
#define RegisterGraphicsResourceData target_02095860
#define LoadFile target_02001304
#define AllocWithFlags target_02002730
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


M2C_UNK FreeHeapLocked();
M2C_UNK FindBlockCHARAndInit();
M2C_UNK InitThreeSlotsInvalid();
M2C_UNK NNS_G2dLoadImage1DMapping();
M2C_UNK RegisterGraphicsResourceData();
u32 * LoadFile();
u32 * AllocWithFlags();

void LoadSceneCharResource(s32 arg0, M2C_UNK arg1, s32 arg2, s32 arg3) {
    struct { u8 bytes[36]; } sp4;
    void *sp0;
    u32 *var_r6;
    s32 temp_r2;
    u32 *temp_r0;

    var_r6 = LoadFile(arg1, 0);
    if (arg3 != 0) {
        temp_r0 = AllocWithFlags((u32) *var_r6 >> 8, 0);
        RegisterGraphicsResourceData(var_r6, temp_r0);
        if (var_r6 != NULL) {
            FreeHeapLocked(var_r6);
        }
        var_r6 = temp_r0;
    }
    sp0 = NULL;
    FindBlockCHARAndInit(var_r6, &sp0);
    InitThreeSlotsInvalid(&sp4);
    temp_r2 = M2C_FIELD(sp0, s32 *, 8);
    if ((temp_r2 >= 0x10) && (temp_r2 <= 0x200010)) {
        if (arg0 & 0x10) {
            NNS_G2dLoadImage1DMapping(sp0, arg2, 1, &sp4);
        }
        if (arg0 & 0x20) {
            NNS_G2dLoadImage1DMapping(sp0, arg2, 2, &sp4);
        }
    }
    if (var_r6 != NULL) {
        FreeHeapLocked(var_r6);
    }
}

