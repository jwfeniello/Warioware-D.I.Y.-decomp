/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitSceneFadeAndResetPos_021de8dc ov028_021de8dc_usa_m2c_consensus_sweep_sp2p4_aggregate
#define InitSceneFadeAndResetPos_021de988 ov028_021de988_usa_m2c_consensus_sweep_sp2p4_aggregate
#define gNoCallback target_020bfc00
#define ShowControlWithParams target_02012198
#define CallInitializeScenePromptControls target_0203566c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK gNoCallback;
void ShowControlWithParams(void *, s32, s32, s32, u8);
void CallInitializeScenePromptControls(void);
void target_021de9d8(void *);

void InitSceneFadeAndResetPos_021de8dc(void *arg0) {
    CallInitializeScenePromptControls();
    target_021de9d8(arg0);
    ShowControlWithParams(arg0 + 0x3158, 1, 0x10, 1, 1U);
    M2C_FIELD(arg0, Copy2 *, 0x320c) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
}

void InitSceneFadeAndResetPos_021de988(void *arg0) {
    target_021de9d8(arg0);
    ShowControlWithParams(arg0 + 0x3158, 1, 0x10, 1, 1U);
    M2C_FIELD(arg0, Copy2 *, 0x320c) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
}

