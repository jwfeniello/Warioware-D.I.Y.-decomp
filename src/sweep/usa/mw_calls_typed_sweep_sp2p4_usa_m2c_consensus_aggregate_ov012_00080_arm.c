/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowControlsAndClearCallback ov012_021e6b04_usa_m2c_consensus_sweep_sp2p4_aggregate
#define SetControlVisibility target_0200ea20
#define gNoCallback target_020bfc00
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK gNoCallback;
void SetControlVisibility(void *, s32);

void ShowControlsAndClearCallback(void *arg0, void *arg1) {
    SetControlVisibility(arg0 + 0x9A54, 1);
    SetControlVisibility(arg0 + 0xC9C4, 1);
    M2C_FIELD(arg0, u8 *, 0x58) = (u8) (M2C_FIELD(arg0, u8 *, 0x58) & ~0x80);
    M2C_FIELD(arg1, Copy2 *, 0xb4) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
}

