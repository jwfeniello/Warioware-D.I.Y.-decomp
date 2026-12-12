/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyGraphicsDataToVram main_02008f1c_usa_calls
#define CopyHalfwords target_020954f0_a3
#define Copy32 target_02095540_a3
#define MemCopy32 target_020955c4_a3
#define MemCopyAsm target_020956d8_a3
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


extern void CopyHalfwords(s32, M2C_UNK *, s32);
extern void Copy32(s32 *, M2C_UNK *, s32);
extern void MemCopy32(u32 *, s32, u32);
extern void MemCopyAsm(void *, u32, u32);
void target_020954f0(s32, M2C_UNK *, s32);
void target_02095540(s32 *, M2C_UNK *, s32);
void target_020955c4(u32 *, s32, u32);
void target_020956d8(void *, u32, u32);

void CopyGraphicsDataToVram(void *arg0, s32 arg1, void *arg2, s32 arg3, u32 arg4) {
    s32 temp_r1;
    s32 temp_r1_2;

    if ((arg2 != NULL) && (arg4 != 0)) {
        temp_r1 = M2C_FIELD(arg0, s32 *, 4);
        if (temp_r1 != 0) {
            if (!(arg4 & 0x1F)) {
                MemCopy32((u32 *)((int)arg2 + arg3), temp_r1 + arg1, arg4);
            }
            if (!(arg4 & 3)) {
                Copy32((int *)((int)arg2 + arg3), (int *)(*(int *)((int)arg0 + 4) + arg1), arg4);
                return;
            }
            temp_r1_2 = M2C_FIELD(arg0, s32 *, 4);
            if (!(arg4 & 1)) {
                CopyHalfwords((int)arg2 + arg3, (int *)(*(int *)((int)arg0 + 4) + arg1), arg4);
                return;
            }
            MemCopyAsm((void *)((int)arg2 + arg3), *(int *)((int)arg0 + 4) + arg1, arg4);
        }
    }
}

