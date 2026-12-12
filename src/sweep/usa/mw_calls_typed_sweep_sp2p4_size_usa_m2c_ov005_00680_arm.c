/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetTransferWidgets10AtE3FC ov005_021fecd8_usa_m2c_sweep_sp2p4_byte_s
#define ResetTransferWidgets5At9B44 ov005_021fed1c_usa_m2c_sweep_sp2p4_byte_s
#define UpdateTransferChoiceWidgets target_02201a5c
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
 UpdateTransferChoiceWidgets();

void ResetTransferWidgets10AtE3FC(void *arg0) {
    u32 var_r8;

    var_r8 = 0;
    do {
        UpdateTransferChoiceWidgets(arg0, (var_r8 * 0x170) + (((void *)arg0) + 0xE3FC), 0, 1);
        var_r8 += 1;
    } while (var_r8 <= 9U);
}

void ResetTransferWidgets5At9B44(void *arg0) {
    u32 var_r8;

    var_r8 = 0;
    do {
        UpdateTransferChoiceWidgets(arg0, (var_r8 * 0x170) + (((void *)arg0) + 0x9B44), 0, 1);
        var_r8 += 1;
    } while (var_r8 <= 4U);
}

