/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitSetupWindow target_0223e494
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


 target_0222de28();
 InitSetupWindow();
extern s32 target_0222c5fc();
extern s32 target_02234848();
extern s32 target_02234a04();
extern s32 target_02234ce0();
extern void *target_02255744;

void ov030_022347bc_usa_context(void) {
    u8 temp_r0;

    if (target_0222c5fc() != 0) {
        return;
    }
    temp_r0 = M2C_FIELD(target_02255744, u8 *, 0x15);
    if (temp_r0 == 0) {
        target_0222de28((s32 *) target_02234848);
        return;
    }
    if (temp_r0 == 2) {
        InitSetupWindow(6, 3, 1, -1, 0);
        target_0222de28((s32 *) target_02234ce0);
        return;
    }
    InitSetupWindow(0x47, 2, 1, -1, 0);
    target_0222de28((s32 *) target_02234a04);
}

