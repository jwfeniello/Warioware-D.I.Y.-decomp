/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RegisterAtExit main_020b6888_usa_context
#define RegisterGlobalDestructor target_020b649c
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


 RegisterGlobalDestructor();
extern M2C_UNK target_021de1c8;
extern s32 target_021de1c4;

s32 RegisterAtExit(s32 *arg0) {
    s32 temp_r2;

    if (target_021de1c4 == 0x40) {
        return -1;
    }
    temp_r2 = (target_021de1c4 * 0xC) + (s32) &target_021de1c8;
    target_021de1c4 += 1;
    RegisterGlobalDestructor(0, (s32) arg0, (void *) temp_r2);
    return 0;
}

