/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FormatRecordLabelText main_02042e48_usa_m2c
#define sprintf target_020ab084
#define GetMessageString target_0200c3cc
#define CountTextCharacters target_0200b4f0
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


 sprintf();
extern M2C_UNK target_020c20fc;
extern M2C_UNK target_020c2104;
extern M2C_UNK target_021a2760;
s32 CountTextCharacters();
s32 GetMessageString();

void FormatRecordLabelText(M2C_UNK arg0, M2C_UNK arg1, s32 arg2) {
    if (CountTextCharacters(arg1) > 1) {
        sprintf(arg0, &target_020c20fc, arg1, GetMessageString(&target_021a2760, arg2 + 0x11));
        return;
    }
    sprintf(arg0, &target_020c2104, arg1, GetMessageString(&target_021a2760, arg2 + 0x11));
}

