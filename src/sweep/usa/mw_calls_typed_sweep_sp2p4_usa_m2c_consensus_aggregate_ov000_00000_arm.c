/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitSceneFadeAndResetPos_021de91c ov000_021de91c_usa_m2c_consensus_sweep_sp2p4_aggregate
#define InitSceneAndControlPosition ov000_021e0860_usa_m2c_consensus_sweep_sp2p4_aggregate
#define gNoCallback target_020bfc00
#define ShowControlWithParams target_02012198
#define InitSceneDisplayResources target_021e08b8
#define LoadMenuTilePanels target_021e1a88
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK gNoCallback;
void ShowControlWithParams(void *, s32, s32, s32, u8);
void InitSceneDisplayResources(void *);
void LoadMenuTilePanels(void *);

void InitSceneFadeAndResetPos_021de91c(void *arg0) {
    InitSceneDisplayResources(arg0);
    ShowControlWithParams(arg0 + 0x9268, 1, 0x1E, 1, 1U);
    M2C_FIELD(arg0, Copy2 *, 0x931c) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
}

void InitSceneAndControlPosition(void *arg0) {
    InitSceneDisplayResources(arg0);
    LoadMenuTilePanels(arg0);
    ShowControlWithParams(arg0 + 0x9268, 1, 0x10, 1, 1U);
    M2C_FIELD(arg0, Copy2 *, 0x931c) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
}

