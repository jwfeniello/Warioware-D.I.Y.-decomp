/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetMenuSceneState ov002_021e553c_usa_m2c_consensus_sweep_sp2p4_aggregate
#define gNoCallback target_020bfc00
#define gScreens target_020c94f4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK gNoCallback;
extern M2C_UNK gScreens;

void ResetMenuSceneState(void *arg0) {
    M2C_FIELD(&gScreens, s32 *, 0x23C) = 0;
    M2C_FIELD(arg0, Copy2 *, 0x12b08) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
}

