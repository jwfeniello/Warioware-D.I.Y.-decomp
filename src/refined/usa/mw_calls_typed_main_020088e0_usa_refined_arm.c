/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadCharacterGraphicsFile main_020088e0_usa_refined
#define FreeHeapLocked target_0200274c
#define FlushCopyGraphicsTiles target_020086d8
#define FindBlockCHARAndInit target_020884bc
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
M2C_UNK FlushCopyGraphicsTiles();
M2C_UNK FindBlockCHARAndInit();
M2C_UNK RegisterGraphicsResourceData();
u32 * LoadFile();
u32 * AllocWithFlags();

void LoadCharacterGraphicsFile(M2C_UNK arg0, M2C_UNK arg1, M2C_UNK arg2, s32 arg3) {
    void *sp0;
    u32 *var_r6;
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
    FlushCopyGraphicsTiles(arg0, M2C_FIELD(sp0, s32 *, 0x14), arg2, M2C_FIELD(sp0, s32 *, 0x10));
    if (var_r6 == NULL) {
        return;
    }
    FreeHeapLocked(var_r6);
}

