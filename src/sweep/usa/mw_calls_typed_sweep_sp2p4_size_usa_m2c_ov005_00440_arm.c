/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshTransferRecordDisplay ov005_021f3868_usa_m2c_sweep_sp2p4_byte_s
#define UpdateTransferChoiceWidgets target_02201a5c
#define UpdateTransferRecordDigits_021f5654 target_021f5654
#define UpdateTransferRecordDigits_021f57c4 target_021f57c4
#define DrawSceneText_021f5970 target_021f5970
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
 UpdateTransferRecordDigits_021f5654();
 UpdateTransferRecordDigits_021f57c4();
 DrawSceneText_021f5970();
 UpdateTransferChoiceWidgets();

void RefreshTransferRecordDisplay(void *arg0, s32 arg1) {
    s32 var_r4;

    var_r4 = 0;
    do {
        UpdateTransferChoiceWidgets(arg0, (var_r4 * 0x170) + (((void *)arg0) + 0x11EAC), 0, 1);
        var_r4 += 1;
    } while (var_r4 < 2);
    UpdateTransferChoiceWidgets(arg0, arg1, 1, 0);
    UpdateTransferRecordDigits_021f5654(arg0);
    UpdateTransferRecordDigits_021f57c4(arg0);
    DrawSceneText_021f5970(arg0);
}

