/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LookupAndDrawResource ov002_021e8b3c_usa_m2c_abi_sweep_sp2p4_natural_s
#define GetDateTimeFields target_0200131c
#define DrawMenuEntryNumberSprites target_021e8bb0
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
M2C_UNK GetDateTimeFields();
void DrawMenuEntryNumberSprites();

void LookupAndDrawResource(void *arg0, u16 arg1, void *arg2, M2C_UNK *arg3) {
    void *sp14;
    void *sp10;
    void *spC;
    s32 sp8;

    if ((arg2 != NULL) && (arg3 != NULL)) {
        sp14 = NULL;
        sp8 = 0;
        sp10 = (void *)1;
        spC = (void *)1;
        GetDateTimeFields(arg1, &sp14, &sp10, &spC, &sp8);
        DrawMenuEntryNumberSprites(arg0, sp14, sp10, spC, arg2, arg3);
    }
}

