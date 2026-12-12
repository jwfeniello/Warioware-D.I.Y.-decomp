/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CloseEditorPanelReset ov019_021e98e0_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define PositionEditorPanelDefault ov019_021e992c_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define PositionEditorPanel_0220421c target_0220421c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK target_020bfc00;
void PositionEditorPanel_0220421c();

s32 CloseEditorPanelReset(void *arg0) {
    PositionEditorPanel_0220421c(arg0, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
    M2C_FIELD(arg0, u8 *, 0xF0BC) = (u8) (M2C_FIELD(arg0, u8 *, 0xF0BC) & ~1);
    M2C_FIELD(arg0, u8 *, 0xEF4C) = (u8) (M2C_FIELD(arg0, u8 *, 0xEF4C) & ~1);
    M2C_FIELD(arg0, s8 *, 0x2B7F3) = 0;
    return 1;
}

s32 PositionEditorPanelDefault(void *arg0) {
    PositionEditorPanel_0220421c(arg0, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
    return 1;
}

