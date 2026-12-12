/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadCardFileWithRetry main_0202b578_usa_field_widths
#define RetryCardOperation target_020076b4
#define FileReadAsync target_02098f04
#define FileRead target_02098f14
#define FS_OpenFile target_02098d78
#define FileResetSeekState target_02098dc0
#define FS_SeekFile target_02098f24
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


extern s32 target_0219f920;
s32 RetryCardOperation(M2C_UNK *);
s32 FS_OpenFile(M2C_UNK *, s32);
s32 FileResetSeekState(M2C_UNK *);
s32 FS_SeekFile(void *, s32, s32);
void FileReadAsync(M2C_UNK *, s32 *, s32);
void FileRead(M2C_UNK *, s32, s32);

void ReadCardFileWithRetry(void *arg0, s32 *arg1, s32 arg2, u8 arg3, u8 arg4, u8 arg5, u8 arg6) {
    if (FS_OpenFile(arg0 + 0x28B58, (s32) arg3) == 0) {
        return;
    }
    if (arg4 == 0) {
        RetryCardOperation(&target_0219f920);
        FS_SeekFile(arg0 + 0x28B58, 0x100, 0);
    }
    if (arg6 != 0) {
        RetryCardOperation(&target_0219f920);
        if (arg4 != 0) {
            FileReadAsync(arg0 + 0x28B58, arg1, (s32) arg5);
        } else {
            FileReadAsync(arg0 + 0x28B58, (u8 *)arg1 + 0x100, (s32) arg5 - 0x100);
        }
        M2C_FIELD(arg0, s32 *, 0x28B18) = 1;
        return;
    }
    RetryCardOperation(&target_0219f920);
    if ((u8) arg4 != 0) {
        FileRead(arg0 + 0x28B58, (s32) arg1, (s32) arg5);
    } else {
        FileRead(arg0 + 0x28B58, (s32) ((u8 *)arg1 + 0x100), (s32) arg5 - 0x100);
    }
    FileResetSeekState(arg0 + 0x28B58);
}
