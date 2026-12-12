/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitEditorTutorialFlag ov019_022066d8_usa_tables
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern M2C_UNK target_021cad24;
extern M2C_UNK target_02208a1c;

void InitEditorTutorialFlag(void *arg0) {
    if (((u8 *)&target_02208a1c)[M2C_FIELD(&target_021cad24, s32 *, 0xB54)] != 0) {
        M2C_FIELD(arg0, s8 *, 0x2B765) = 1;
        return;
    }
    M2C_FIELD(arg0, s8 *, 0x2B765) = 0;
    M2C_FIELD(arg0, s16 *, 0x5ED00) = -1;
    M2C_FIELD(arg0, s16 *, 0x5ED02) = -1;
}

