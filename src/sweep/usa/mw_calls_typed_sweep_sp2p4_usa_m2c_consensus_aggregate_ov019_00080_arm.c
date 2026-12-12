/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CancelEditorChoiceStep ov019_021ef828_usa_m2c_consensus_sweep_sp2p4_aggregate
#define BackOutOfEditorRuleStep ov019_021ef94c_usa_m2c_consensus_sweep_sp2p4_aggregate
#define ResetEditorControlCallbacks ov019_021efb04_usa_m2c_consensus_sweep_sp2p4_aggregate
#define AdvanceSequenceCounter target_02001c50
#define SetControlVisibility target_0200ea20
#define LoadEditorRecordControls target_021fdb88
#define StopSoundHandle_02005be0 target_02005be0
#define SetControlPositionAndRefresh target_0200ef44
#define LoadEditorChoiceGrid target_021fe0d0
#define IsObjectRuleSlotUsed target_02030a34
#define IsSceneEnabled target_02039dbc
#define SeekControlAnimationToEnd target_0200e360
#define ApplySpriteIfEnabled target_02005b84
#define UpdateAnimationTimer target_0200d814
#define SelectFirstEditorTab target_021e8274
#define RefreshEditorObjectToolbar target_021fd5b0
#define OpenEditorChoiceGridPanel target_021ffe5c
#define OpenEditorObjectSlotPanel target_02202c3c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_021cad24;
s32 IsObjectRuleSlotUsed(void *, s32, s32);
s32 IsSceneEnabled(void);
u32 SeekControlAnimationToEnd(void *);
void AdvanceSequenceCounter(void *, s32);
void ApplySpriteIfEnabled(void *, s32);
void StopSoundHandle_02005be0(void *, s32);
void UpdateAnimationTimer(void *);
void SetControlVisibility(void *, s32);
void SetControlPositionAndRefresh(void *, s16, s16);
void SelectFirstEditorTab(void *, void *);
void RefreshEditorObjectToolbar(void *, s32, s32, s32);
void LoadEditorRecordControls(void *, s32);
void LoadEditorChoiceGrid(void *, s32);
void OpenEditorChoiceGridPanel(void *, s32);
void OpenEditorObjectSlotPanel(void *, s32);

void CancelEditorChoiceStep(void *arg0, void *arg1) {
    s32 temp_r0;

    M2C_FIELD(arg1, Copy2 *, 0x5c) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    M2C_FIELD(arg1, Copy2 *, 0xb4) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    SetControlVisibility(arg1, 0);
    SetControlPositionAndRefresh(arg1, 0, 0);
    SetControlVisibility(arg0 + 0x11C80, 0);
    StopSoundHandle_02005be0(arg0 + 0x29E0, 0);
    M2C_FIELD(arg0, u8 *, 0x4364) = (u8) (M2C_FIELD(arg0, u8 *, 0x4364) & ~1);
    SeekControlAnimationToEnd(arg0 + 0x4338);
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x2B730);
    switch (temp_r0) {
    case 0x1C:
        M2C_FIELD(arg0, s32 *, 0x2B734) = 0xE;
        AdvanceSequenceCounter(arg0 + 0x2B730, 0);
        LoadEditorChoiceGrid(arg0, 0);
        return;
    case 0x3F:
        M2C_FIELD(arg0, s32 *, 0x2B734) = 0x1E;
        AdvanceSequenceCounter(arg0 + 0x2B730, 0);
        LoadEditorChoiceGrid(arg0, 0);
        return;
    case 0x44:
        M2C_FIELD(arg0, s32 *, 0x2B734) = 0x42;
        AdvanceSequenceCounter(arg0 + 0x2B730, 0);
        OpenEditorChoiceGridPanel(arg0, 0);
        return;
    }
}

void BackOutOfEditorRuleStep(void *arg0, void *arg1) {
    s32 temp_r0;

    M2C_FIELD(arg1, Copy2 *, 0x5c) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    M2C_FIELD(arg1, Copy2 *, 0xb4) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    SetControlVisibility(arg1, 0);
    SetControlPositionAndRefresh(arg1, 0, 0);
    SetControlVisibility(arg0 + 0x11C80, 0);
    StopSoundHandle_02005be0(arg0 + 0x29E0, 0);
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x2B730);
    switch (temp_r0) {
    case 0xC:
        if (IsObjectRuleSlotUsed(M2C_FIELD(&target_021cad24, void **, 0xB2C), M2C_FIELD(arg0, s32 *, 0x2B768), M2C_FIELD(arg0, s32 *, 0x2B76C)) != 0) {
            M2C_FIELD(arg0, s32 *, 0x2B734) = 1;
            AdvanceSequenceCounter(arg0 + 0x2B730, 0);
            LoadEditorRecordControls(arg0, 0);
            return;
        }
        M2C_FIELD(arg0, s32 *, 0x2B734) = 0;
        AdvanceSequenceCounter(arg0 + 0x2B730, 0);
        RefreshEditorObjectToolbar(arg0, 1, 1, 0);
        if (IsSceneEnabled() != 0) {
            ApplySpriteIfEnabled(arg0 + 0x29E8, 0x168);
        }
        SelectFirstEditorTab(arg0, NULL);
        return;
    case 0x1C:
        M2C_FIELD(arg0, s32 *, 0x2B734) = 1;
        AdvanceSequenceCounter(arg0 + 0x2B730, 0);
        LoadEditorRecordControls(arg0, 0);
        return;
    case 0x3F:
        M2C_FIELD(arg0, s32 *, 0x2B734) = 1;
        AdvanceSequenceCounter(arg0 + 0x2B730, 0);
        LoadEditorRecordControls(arg0, 0);
        return;
    case 0x44:
        M2C_FIELD(arg0, s32 *, 0x2B734) = 0x40;
        AdvanceSequenceCounter(arg0 + 0x2B730, 0);
        OpenEditorObjectSlotPanel(arg0, 0);
        return;
    }
}

void ResetEditorControlCallbacks(void *arg0, void *arg1) {
    M2C_FIELD(arg0, u8 *, 0x58) = (u8) (M2C_FIELD(arg0, u8 *, 0x58) & ~0x80);
    M2C_FIELD(arg1, Copy2 *, 0x5c) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    M2C_FIELD(arg1, Copy2 *, 0xb4) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    UpdateAnimationTimer(arg1 + 0x24);
}

