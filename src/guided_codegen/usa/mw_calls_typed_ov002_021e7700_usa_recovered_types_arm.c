/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsMenuCursorSelectable ov002_021e7700_usa_recovered_types
#define IsTutorialScriptDone target_02034e88
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

struct Data_IsMenuStateIdle_arg0 {
    u8 padding_0[8];
    u32 field_8;
};
extern M2C_UNK target_021a4d24;
extern struct Data_IsMenuStateIdle_arg0 target_021cc990;
s32 IsTutorialScriptDone(struct Data_IsMenuStateIdle_arg0 *);

s32 IsMenuCursorSelectable(void *arg0) {
    u32 temp_r0;

    if (IsTutorialScriptDone(&target_021cc990) == 0) {
        return 0;
    }
    u8 field_value_6 = M2C_FIELD(arg0, u8 *, 0x2DC52);
    temp_r0 = field_value_6;
    if ((((struct { unsigned char first:1; unsigned char second:1; } *)&M2C_FIELD(arg0, u8 *, 0x2DC52))->first != 0) && (((struct { unsigned char first:1; unsigned char second:1; } *)&M2C_FIELD(arg0, u8 *, 0x2DC52))->second != 0)) {
        return 1;
    }
    if (M2C_FIELD(&target_021a4d24, s32 *, 0xB2C) & 4) {
        return 1;
    }
    if (M2C_FIELD(&target_021a4d24, s32 *, 0xB2C) & 8) {
        return 1;
    }
    if (M2C_FIELD(&target_021a4d24, s32 *, 0xB2C) & 0x10) {
        return 1;
    }
    if (M2C_FIELD(&target_021a4d24, s32 *, 0xB2C) & 0x20) {
        return 1;
    }
    if (M2C_FIELD(&target_021a4d24, s32 *, 0xB2C) & 0x40) {
        return 1;
    }
    if (M2C_FIELD(&target_021a4d24, s32 *, 0xB2C) & 0x80) {
        return 1;
    }
    if (M2C_FIELD(&target_021a4d24, s32 *, 0xB2C) & 0x100) {
        return 1;
    }
    return 0;
}
