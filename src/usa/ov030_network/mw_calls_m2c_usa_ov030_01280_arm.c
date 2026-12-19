/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define scrollbar_stepBar ov030_0223be68_usa_m2c
#define scrollbar_playSound ov030_0223bdf0_usa_m2c
#define FX_DivS32 target_0208f7e8
/* NAMES END */

typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 target_0223d204();
 target_0223d224();
 target_022438d8();
extern void *target_022557a0;
extern void *target_022557a8;
s32 FX_DivS32();

void ov030_0223c5c4_usa_m2c(void) {
    target_022438d8(&target_022557a8);
}

void scrollbar_stepBar(s8 arg0) {
    s8 var_r1;

    M2C_FIELD(target_022557a0, s8 *, 0x1C) = arg0;
    if (arg0 == 2) {
        var_r1 = 4;
    } else {
        var_r1 = 6;
    }
    M2C_FIELD(target_022557a0, s8 *, 0x1D) = var_r1;
}

void scrollbar_playSound(s32 arg0) {
    s32 var_r0;
    s32 var_r1;
    s32 var_r4;

    var_r4 = M2C_FIELD(target_022557a0, u8 *, 0x1A) - arg0;
    if (var_r4 < 0) {
        var_r4 = 0 - var_r4;
    }
    if (var_r4 < 2) {
        var_r0 = 0;
    } else {
        var_r0 = 0x7F;
        if (var_r4 < 6) {
            var_r0 = FX_DivS32(0x7F, 6 - var_r4);
        }
    }
    target_0223d204(var_r0);
    if (var_r4 < 2) {
        var_r1 = -0x100;
    } else if (var_r4 >= 6) {
        var_r1 = 0x100;
    } else {
        var_r1 = FX_DivS32(0x200, 6 - var_r4) - 0x100;
    }
    target_0223d224(0xFFFF, var_r1);
}

