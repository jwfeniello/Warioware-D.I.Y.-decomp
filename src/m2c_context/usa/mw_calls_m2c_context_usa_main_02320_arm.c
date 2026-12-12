/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetField00 target_0204f800
#define MemCopyBytes target_020a8c44
#define GetArrayElement target_0204f808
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


 MemCopyBytes();
extern s32 GetField00();
extern s32 GetArrayElement();
extern s32 target_02056c44();

s32 main_02056cd8_usa_context(void *arg0, s32 arg1) {
    s32 temp_r0_2;
    s32 temp_r2;
    s32 var_r4;
    s32 var_r5;
    void *temp_r0;

    var_r4 = M2C_FIELD(arg0, s32 *, 8) + 1;
    var_r5 = 0;
    if (var_r4 < GetField00(M2C_FIELD(arg0, s32 **, 0))) {
loop_1:
        temp_r0 = (void *) GetArrayElement(M2C_FIELD(arg0, s32 **, 0), var_r4);
        temp_r2 = M2C_FIELD(arg0, s32 *, 8);
        temp_r0_2 = M2C_FIELD(temp_r0, s32 *, 0x14);
        if (temp_r0_2 == temp_r2) {
            if ((arg1 == 0) || (target_02056c44(arg1, temp_r0) != 0)) {
                var_r5 += 1;
            }
            goto block_6;
        }
        if (temp_r0_2 >= temp_r2) {
block_6:
            var_r4 += 1;
            if (var_r4 < GetField00(M2C_FIELD(arg0, s32 **, 0))) {
                goto loop_1;
            }
        }
    }
    return var_r5;
}

s32 main_02057418_usa_context(void *arg0, s32 arg1, s32 arg2) {
    if (arg2 == 0) {
        return 1;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0xC) < arg2) {
        return 0;
    }
    MemCopyBytes((s8 *) arg1, M2C_FIELD(arg0, s32 *, 4) + M2C_FIELD(arg0, s32 *, 0x10), arg2);
    M2C_FIELD(arg0, s32 *, 0x10) = (s32) (M2C_FIELD(arg0, s32 *, 0x10) + arg2);
    return 1;
}

