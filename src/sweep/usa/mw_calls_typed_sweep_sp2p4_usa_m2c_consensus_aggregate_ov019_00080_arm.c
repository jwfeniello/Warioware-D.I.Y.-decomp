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
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
typedef struct { u32 word[2]; } Copy2;
typedef struct { u32 word[3]; } Copy3;
typedef struct { u32 word[4]; } Copy4;
typedef struct { u32 word[5]; } Copy5;
typedef struct { u32 word[6]; } Copy6;
typedef struct { u32 word[7]; } Copy7;
typedef struct { u32 word[8]; } Copy8;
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

