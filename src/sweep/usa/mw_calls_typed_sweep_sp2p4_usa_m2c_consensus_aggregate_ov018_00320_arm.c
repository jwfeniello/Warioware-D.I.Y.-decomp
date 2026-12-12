/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LinkCastChildToSelfAndResetPos ov018_021f8604_usa_m2c_consensus_sweep_sp2p4_aggregate
#define HidePanelIfFlagSet ov018_021f9514_usa_m2c_consensus_sweep_sp2p4_aggregate
#define RefreshEditorCounterDisplay ov018_021f9560_usa_m2c_consensus_sweep_sp2p4_aggregate
#define SetAnimationActive target_0200ee2c
#define DynamicCast target_020b6384
#define EnableButtonAndRefresh target_0200e47c
#define UpdateEditorAnimationE8 target_02011910
#define SetEntryAnimation target_02011960
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_0220c3dc;
extern s32 target_020c0544;
extern s32 target_020c165c;
s32 DynamicCast(s32 *, M2C_UNK *, M2C_UNK *, s32);
void EnableButtonAndRefresh(void *);
void SetAnimationActive(void *, s32);
void UpdateEditorAnimationE8(void *);
void SetEntryAnimation(void *, s32, s32);

void LinkCastChildToSelfAndResetPos(void *arg0) {
    s32 *var_r0;

    var_r0 = M2C_FIELD(arg0, s32 **, 8);
    if (var_r0 != NULL) {
        var_r0 = (s32 *) DynamicCast(var_r0, &target_020c0544, &target_020c165c, -1);
    }
    if (var_r0 == NULL) {
        return;
    }
    M2C_FIELD(var_r0, s32 **, 0x154) = (s32 *) M2C_FIELD(arg0, s32 **, 8);
    M2C_FIELD(var_r0, Copy2 *, 0x158) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
}

void HidePanelIfFlagSet(void *arg0, void *arg1) {
    if (((u32) (M2C_FIELD(arg0, u8 *, 0x124) << 0x1C) >> 0x1F) == 0) {
        return;
    }
    M2C_FIELD(arg1, Copy2 *, 0x5c) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    M2C_FIELD(arg0, s32 *, 0x2460) = 1;
    SetAnimationActive(arg0 + 0x24DC, 0);
}

void RefreshEditorCounterDisplay(void *arg0, void *arg1) {
    UpdateEditorAnimationE8(arg0 + 0x236C);
    SetEntryAnimation(arg0 + 0x24DC, 1, M2C_FIELD(arg0, u16 *, 0xE4) + M2C_FIELD(arg0, u8 *, 0x350E));
    EnableButtonAndRefresh(arg0 + 0x24DC);
    SetAnimationActive(arg0 + 0x24DC, 0);
    M2C_FIELD(arg1, Copy2 *, 0xb4) = M2C_FIELD(&target_0220c3dc, const Copy2 *, 0x0);
}

