/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetEditorTextField ov002_021ecc78_usa_m2c_consensus_sweep_sp2p4_aggregate
#define gNoCallback target_020bfc00
#define SetAnimationActive target_0200ee2c
#define DrawEditorTextFieldTiles target_020399c8
#define SetBackgroundControlValue target_02043aa0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK gNoCallback;
void SetAnimationActive(void *, s32);
void DrawEditorTextFieldTiles(void *, s32);
void SetBackgroundControlValue(void *, s32);

void ResetEditorTextField(void *arg0, void *arg1) {
    M2C_FIELD(arg1, Copy2 *, 0xac) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
    DrawEditorTextFieldTiles(arg0 + 0x17900, (s32) M2C_FIELD(arg0, u8 *, 0x179BC));
    SetAnimationActive(arg0 + 0x17900, 0);
    M2C_FIELD(arg0, Copy2 *, 0x179b4) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
    SetBackgroundControlValue(arg0 + 0x23E8, 0x18);
}

