/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MemCopyBytes target_020a8c44
#define DestructAndReturnSelf_020a8cb0 target_020a8cb0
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
 DestructAndReturnSelf_020a8cb0();
extern M2C_UNK target_02254130;
extern M2C_UNK target_0225429c;

s32 ov030_02229214_usa_m2c(s32 arg0, s32 arg1) {
    s32 temp_r0;
    s32 temp_r4;

    temp_r4 = arg0 * arg1;
    temp_r0 = M2C_FIELD(&target_02254130, s32 (**)(s32), 4)(temp_r4);
    if (temp_r0 != 0) {
        DestructAndReturnSelf_020a8cb0(temp_r0, 0, temp_r4);
    }
    return temp_r0;
}

s32 ov030_02229464_usa_m2c(M2C_UNK arg0) {
    MemCopyBytes(arg0, &target_0225429c, 0xE8);
    return 1;
}

