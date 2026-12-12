/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowCreationModeControl ov012_021df8bc_usa_m2c_consensus_sweep_sp2p4_aggregate
#define AnimateCreationModePanelTilemap ov012_021e3114_usa_m2c_consensus_sweep_sp2p4_aggregate
#define gNoCallback target_020bfc00
#define CopyTilemap target_02008fe0
#define ShowControlWithParams target_02012198
#define AnimateCreationModePanels target_021e2da4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK gNoCallback;
extern M2C_UNK target_021a0b20;
extern s32 target_021a2bd4;
extern s32 target_021a2ca4;
extern s32 target_021a2ca8;
extern s32 target_021a2cb0;
extern s32 target_021a2cb4;
extern u8 target_021a2b66;
void CopyTilemap(void *, s32, s32, void *);
void ShowControlWithParams(void *, s32, s32, s32, u8);
void target_021e00d8(void *);
void AnimateCreationModePanels(void *);

void ShowCreationModeControl(void *arg0) {
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), s32 *, 0x74) != 0x1C) {
        target_021a2cb0 = 0;
        target_021a2cb4 = 1;
        target_021a2b66 = 0;
        target_021a2ca8 = 0;
        target_021a2ca4 = 0;
        target_021a2bd4 = 0;
    }
    target_021e00d8(arg0);
    ShowControlWithParams(arg0 + 0x1E414, 1, 0x10, 1, 1U);
    M2C_FIELD(arg0, Copy2 *, 0x1e4c8) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
}

void AnimateCreationModePanelTilemap(void *arg0) {
    s32 temp_r2;
    s32 temp_r2_2;

    temp_r2 = M2C_FIELD(arg0, s32 *, 0x182F8);
    CopyTilemap(&target_021a0b20, 4, 4, (void *) (((((s32) (temp_r2 + ((u32) (temp_r2 >> 0xB) >> 0x14)) >> 0xE) & 1) * 0x14) + (s32) (arg0 + 0x2834)));
    temp_r2_2 = M2C_FIELD(arg0, s32 *, 0x182F8);
    if ((s32) ((s32) (temp_r2_2 + ((u32) (temp_r2_2 >> 0xB) >> 0x14)) >> 0xC) < 0x1E) {
        return;
    }
    M2C_FIELD(arg0, Copy2 *, 0x18348) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
    AnimateCreationModePanels(arg0);
}

