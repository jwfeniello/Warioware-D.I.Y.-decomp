/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ComputeTempoScaledTime ov018_021f7588_usa_m2c_callsite_sweep_sp2p4_natural
#define _s32_div_f target_020b3f68_a3
#define GetCurrentSoundSelectionByte target_021f78a0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

s32  _s32_div_f(s32, s32, s32);
s32 target_020b3f68(s32, s32);
u8 GetCurrentSoundSelectionByte(void *);

void ComputeTempoScaledTime(void *arg0) {
    s32 temp_r2;

    temp_r2 = GetCurrentSoundSelectionByte(arg0) + 6;
    target_020b3f68(_s32_div_f(M2C_FIELD(arg0, s32 *, 0x1C5F8), temp_r2 * 0x155, temp_r2), 0x3C);
}

