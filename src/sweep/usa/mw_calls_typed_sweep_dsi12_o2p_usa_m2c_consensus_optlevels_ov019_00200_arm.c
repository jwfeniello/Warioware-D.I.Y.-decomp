/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyCurrentEditorCellData ov019_021fd558_usa_m2c_consensus_sweep_dsi12_natural_o2p
#define CountUsedEditorObjectSlots target_0202eca8
#define MemCopyAsm target_020956d8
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
extern void *target_021cb850;
s32 CountUsedEditorObjectSlots(void *, s32, s32, M2C_UNK *);
void MemCopyAsm(void *, u32, u32);

void CopyCurrentEditorCellData(void *arg0) {
    CountUsedEditorObjectSlots(target_021cb850, M2C_FIELD(arg0, s32 *, 0x2B768), M2C_FIELD(arg0, s32 *, 0x2B76C), arg0 + 0x2B770);
    MemCopyAsm(arg0 + 0x2B848, (M2C_FIELD(arg0, s32 *, 0x2B76C) * 6) + (s32) (target_021cb850 + 0xE5B9), 6U);
}

