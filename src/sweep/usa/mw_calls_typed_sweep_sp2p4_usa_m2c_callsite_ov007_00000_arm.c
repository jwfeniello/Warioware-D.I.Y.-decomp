/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitGridCellTable ov007_021deea0_usa_m2c_callsite_sweep_sp2p4_byte
#define CallInitializeScenePromptControls target_0203566c_a4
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
void  CallInitializeScenePromptControls(s32, s32, s32, s32);
void target_021defec(void *);

void InitGridCellTable(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0xF360) = 0;
    M2C_FIELD(arg0, s32 *, 0xF364) = 0;
    M2C_FIELD(arg0, s32 *, 0xF36C) = 0;
    M2C_FIELD(arg0, s32 *, 0xF370) = 1;
    M2C_FIELD(arg0, s32 *, 0xF378) = 0;
    M2C_FIELD(arg0, s32 *, 0xF37C) = 2;
    M2C_FIELD(arg0, s32 *, 0xF384) = 0;
    M2C_FIELD(arg0, s32 *, 0xF388) = 3;
    M2C_FIELD(arg0, s32 *, 0xF390) = 0;
    M2C_FIELD(arg0, s32 *, 0xF394) = 4;
    M2C_FIELD(arg0, s32 *, 0xF39C) = 1;
    M2C_FIELD(arg0, s32 *, 0xF3A0) = 0;
    M2C_FIELD(arg0, s32 *, 0xF3A8) = 1;
    M2C_FIELD(arg0, s32 *, 0xF3AC) = 1;
    M2C_FIELD(arg0, s32 *, 0xF3B4) = 1;
    M2C_FIELD(arg0, s32 *, 0xF3B8) = 2;
    M2C_FIELD(arg0, s32 *, 0xF3C0) = 1;
    M2C_FIELD(arg0, s32 *, 0xF3C4) = 3;
    M2C_FIELD(arg0, s32 *, 0xF3CC) = 1;
    M2C_FIELD(arg0, s32 *, 0xF3D0) = 4;
    CallInitializeScenePromptControls((s32) arg0, (s32) (((void *)arg0) + 0xF000), 4, 3);
    target_021defec(arg0);
}

