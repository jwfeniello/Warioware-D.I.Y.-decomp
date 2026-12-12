/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearTransferRecordSlots ov005_021f0c44_usa_m2c_sweep_sp2p4_natural_s
#define ResetTransferRecordWidgetPair ov005_021f15b0_usa_m2c_sweep_sp2p4_byte_s
#define MemFill32_0209561c target_0209561c
#define SetTransferRecordLength target_021f0cb0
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
 MemFill32_0209561c();
 SetTransferRecordLength();
 UpdateTransferChoiceWidgets();
extern void *target_021a2b90;

void ClearTransferRecordSlots(s32 arg0) {
    s32 var_r9;

    var_r9 = 0;
    M2C_FIELD(target_021a2b90, s32 *, 0x1738) = 0;
    do {
        SetTransferRecordLength(arg0, var_r9, 0);
        MemFill32_0209561c((var_r9 * 0xDD) + (s32) (target_021a2b90 + 0x189C), 0, 0xDD);
        var_r9 += 1;
    } while (var_r9 < 2);
}

void ResetTransferRecordWidgetPair(void *arg0) {
    u32 var_r8;

    var_r8 = 0;
    do {
        UpdateTransferChoiceWidgets(arg0, (var_r8 * 0x170) + (((void *)arg0) + 0x11BCC), 0, 1);
        var_r8 += 1;
    } while (var_r8 <= 1U);
}

