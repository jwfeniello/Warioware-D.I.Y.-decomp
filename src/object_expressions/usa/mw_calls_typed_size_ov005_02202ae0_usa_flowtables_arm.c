/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FindTransferRecordSlot ov005_02202ae0_usa_flowtables
#define IsValidArchiveHeader target_0202da58
#define FindRecordSlotIndex target_0202daa4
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


s32 IsValidArchiveHeader(void *);
s32 FindRecordSlotIndex(void *, void *);

s32 FindTransferRecordSlot(void *arg0, s32 arg1, s32 arg2, s32 *arg3) {
    s32 var_r8;
    void *temp_r9;

    for (var_r8 = 0; var_r8 < 0x5A; var_r8 += 1) {
    temp_r9 = M2C_FIELD(arg0, s32 *, 0x39FA4) + (arg1 * 0x5B00) + (var_r8 << 8);
    if ((IsValidArchiveHeader(temp_r9) != 0) && (FindRecordSlotIndex(temp_r9, (void *) arg2) != 0)) {
        if (arg3 != NULL) {
            *arg3 = var_r8;
        }
        return 1;
    }
    }
    return 0;
}

