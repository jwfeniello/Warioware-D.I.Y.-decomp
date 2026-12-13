/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FormatRecordLabelText main_02042e48_usa_m2c
#define sprintf target_020ab084
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define CountTextCharacters target_0200b4f0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef s32 M2C_UNK;

 sprintf();
extern M2C_UNK target_020c20fc;
extern M2C_UNK target_020c2104;
extern M2C_UNK gMessageBank;
s32 CountTextCharacters();
s32 GetMessageString();

void FormatRecordLabelText(M2C_UNK arg0, M2C_UNK arg1, s32 arg2) {
    if (CountTextCharacters(arg1) > 1) {
        sprintf(arg0, &target_020c20fc, arg1, GetMessageString(&gMessageBank, arg2 + 0x11));
        return;
    }
    sprintf(arg0, &target_020c2104, arg1, GetMessageString(&gMessageBank, arg2 + 0x11));
}

