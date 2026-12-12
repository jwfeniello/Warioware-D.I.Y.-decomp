/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetTransferGridControlsVisible ov005_021f473c_usa_m2c_sweep_sp2p4_byte_s
#define SetControlVisibility target_0200ea20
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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
 SetControlVisibility();

void SetTransferGridControlsVisible(void *arg0, s32 arg1) {
    s32 var_r7;
    s32 var_r8;

    var_r7 = 0;
    do {
        var_r8 = 0;
loop_2:
        SetControlVisibility((var_r8 * 0x170) + ((var_r7 * 0x2E0) + (((void *)arg0) + 0x13F24)), arg1);
        var_r8 += 1;
        if (var_r8 < 2) {
            goto loop_2;
        }
        var_r7 += 1;
    } while (var_r7 < 2);
}

