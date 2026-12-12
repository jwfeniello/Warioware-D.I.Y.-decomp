/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetPositionAndScroll ov016_021e1188_usa_m2c_consensus_sweep_sp2p4_aggregate
#define ResetTouchStateAndScroll ov016_021e11b4_usa_m2c_consensus_sweep_sp2p4_aggregate
#define gScreens target_020c94f4
#define gNoCallback target_020bfc00
#define SetScrollRange target_021e3fac
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK gNoCallback;
extern M2C_UNK gScreens;
void SetControlVisibility(void *, s32);
void SetScrollRange(void *, s32, s32);

void ResetPositionAndScroll(void *arg0, void *arg1) {
    M2C_FIELD(arg1, Copy2 *, 0xb4) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
    SetScrollRange(arg0, 0x2000, 0x1000);
}

void ResetTouchStateAndScroll(void *arg0) {
    SetControlVisibility(arg0 + 0x94D8, 0);
    M2C_FIELD(arg0, Copy2 *, 0x978c) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
    M2C_FIELD(&gScreens, s32 *, 0x138) = (s32) ((M2C_FIELD(&gScreens, s32 *, 0x138) & ~5) | 8);
    M2C_FIELD(&gScreens, s32 *, 0x1EC) = 0;
    M2C_FIELD(&gScreens, s32 *, 0x1F0) = 0;
    SetScrollRange(arg0, 0x1000, 0x2000);
}

