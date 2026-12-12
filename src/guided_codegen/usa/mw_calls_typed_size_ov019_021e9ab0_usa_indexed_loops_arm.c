/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PositionObjectSelectionCursor ov019_021e9ab0_usa_indexed_loops
#define SetEntryAnimation target_02011960
#define CountActiveMicrogameObjects target_020313b4_a2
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


extern M2C_UNK target_021cad24;
s32  CountActiveMicrogameObjects(s32, s32);
void SetEntryAnimation(void *, s32, s32);

void PositionObjectSelectionCursor(void *arg0) {
    s32 temp_r0;
    s32 temp_r4;
    s32 var_ip;
    u32 temp_r0_2;
    void *temp_r0_3;

    temp_r0 = CountActiveMicrogameObjects(M2C_FIELD(&target_021cad24, s32 *, 0xB2C), (s32) &target_021cad24);
    for (var_ip = 0; var_ip < temp_r0; var_ip++) {
        if (M2C_FIELD(arg0, s32 *, 0x2B768) == M2C_FIELD((arg0 + var_ip), s8 *, 0x2B74D)) {
            break;
        }
    }
    temp_r0_2 = 0xF - temp_r0;
    temp_r4 = var_ip + ((s32) (temp_r0_2 + (temp_r0_2 >> 0x1F)) >> 1);
    if (temp_r4 >= 8) {
        SetEntryAnimation(arg0 + 0x23170, 0, 0);
        M2C_FIELD(arg0, s16 *, 0x23184) = 0x70;
        M2C_FIELD(arg0, s16 *, 0x23186) = (((0xE - temp_r4) * 6) + 0x30);
        return;
    }
    if (temp_r4 == 7) {
        SetEntryAnimation(arg0 + 0x23170, 0, 1);
        M2C_FIELD(arg0, s16 *, 0x23184) = 0x70;
        M2C_FIELD(arg0, s16 *, 0x23186) = (s16) (((0xD - temp_r4) * 6) + 0x30);
        return;
    }
    if (temp_r4 == 6) {
        SetEntryAnimation(arg0 + 0x23170, 0, 2);
        M2C_FIELD(arg0, s16 *, 0x23184) = 0x70;
        M2C_FIELD(arg0, s16 *, 0x23186) = (s16) (((0xC - temp_r4) * 6) + 0x30);
        return;
    }
    temp_r0_3 = arg0 + 0x23170;
    if (temp_r4 >= 4) {
        SetEntryAnimation(temp_r0_3, 0, 4);
        M2C_FIELD(arg0, s16 *, 0x23184) = (s16) (((temp_r4 - 1) * 0xC) + 0x30);
        M2C_FIELD(arg0, s16 *, 0x23186) = 0x60;
        return;
    }
    SetEntryAnimation(temp_r0_3, 0, 3);
    M2C_FIELD(arg0, s16 *, 0x23184) = (s16) ((temp_r4 * 0xC) + 0x30);
    M2C_FIELD(arg0, s16 *, 0x23186) = 0x60;
}
