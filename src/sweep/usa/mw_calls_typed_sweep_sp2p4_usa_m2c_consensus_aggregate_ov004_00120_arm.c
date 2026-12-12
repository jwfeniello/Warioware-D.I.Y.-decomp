/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowFadeTilemapControl_Fade159 ov004_021e8844_usa_m2c_consensus_sweep_sp2p4_aggregate
#define ShowFadeTilemapControl_Fade15A ov004_021e88d4_usa_m2c_consensus_sweep_sp2p4_aggregate
#define RefreshMenuSelectionAndFade ov004_021e8d7c_usa_m2c_consensus_sweep_sp2p4_aggregate
#define SelectSceneLevelScript ov004_021e9c58_usa_m2c_consensus_sweep_sp2p4_aggregate
#define ResetMenuStorageMessage ov004_021ea0a4_usa_m2c_consensus_sweep_sp2p4_aggregate
#define LoadTileResourceAt target_02008fac
#define ShowControlWithParams target_02012198
#define SelectScriptForSceneLevel target_02034cdc
#define GetSceneSelectionIndex_021ea560 target_021ea560
#define StartScreenFadeOnce target_02005f30
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define RequestSceneMode target_02002298
#define SetMenuMessageTextExpanded target_02043ae4
#define CheckMenuStorageNotifications target_021e3b8c
#define SetupMenuSpriteTilemap target_021e5fcc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020ca010;
extern M2C_UNK target_021a0af8;
extern M2C_UNK target_021a0b34;
extern M2C_UNK target_021cc990;
extern s16 target_021a2b76;
extern s32 gMessageBank;
extern u8 target_021a2b5d;
extern u8 target_021a2b71;
extern u8 target_021a2b73;
s16 GetSceneSelectionIndex_021ea560(void *, u8);
s8 * GetMessageString(M2C_UNK *, s32);
void RequestSceneMode(void *, s32);
void StartScreenFadeOnce(void *, s32);
void LoadTileResourceAt(void *, s32, void *);
void ShowControlWithParams(void *, s32, s32, s32, u8);
void SelectScriptForSceneLevel(void *, s32, s32, s32);
void SetMenuMessageTextExpanded(void *, s32);
void CheckMenuStorageNotifications(void *, u32);
void SetupMenuSpriteTilemap(void *, s16, u8);

void ShowFadeTilemapControl_Fade159(void *arg0) {
    LoadTileResourceAt(&target_021a0b34, 0, arg0 + 0x2F70);
    LoadTileResourceAt(&target_021a0af8, 0, arg0 + 0x2FFC);
    ShowControlWithParams(arg0 + 0x239E0, 1, 8, 1, 1U);
    M2C_FIELD(arg0, Copy2 *, 0x23a94) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    StartScreenFadeOnce(&target_020ca010, 0x159);
}

void ShowFadeTilemapControl_Fade15A(void *arg0) {
    LoadTileResourceAt(&target_021a0b34, 0, arg0 + 0x2F84);
    LoadTileResourceAt(&target_021a0af8, 0, arg0 + 0x3010);
    ShowControlWithParams(arg0 + 0x239E0, 1, 8, 1, 1U);
    M2C_FIELD(arg0, Copy2 *, 0x23a94) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    StartScreenFadeOnce(&target_020ca010, 0x15A);
}

void RefreshMenuSelectionAndFade(void *arg0) {
    SetupMenuSpriteTilemap(arg0, target_021a2b76, M2C_FIELD(arg0, u8 *, 0x2B71));
    ShowControlWithParams(arg0 + 0x239E0, 1, 0x10, 1, 1U);
    M2C_FIELD(arg0, Copy2 *, 0x23a94) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
}

void SelectSceneLevelScript(void *arg0) {
    u8 temp_r4;
    u8 temp_r6;

    temp_r4 = target_021a2b5d;
    RequestSceneMode(M2C_FIELD(arg0, void **, 0x10), 0x1D);
    switch (target_021a2b73) {
    case 0:
        temp_r6 = target_021a2b71;
        SelectScriptForSceneLevel(&target_021cc990, 0, (s32) temp_r6, (s32) GetSceneSelectionIndex_021ea560(arg0, temp_r4));
        break;
    case 1:
        SelectScriptForSceneLevel(&target_021cc990, 1, 0, 0);
        break;
    case 2:
        SelectScriptForSceneLevel(&target_021cc990, 2, 0, 0);
        break;
    }
    if ((target_021a2b73 == 0) && (target_021a2b71 == 1)) {
        if ((GetSceneSelectionIndex_021ea560(arg0, temp_r4) == 7) && (M2C_FIELD(arg0, u8 *, 0x2B39) == 8)) {
            target_021a2b5d = 3;
            M2C_FIELD(arg0, Copy2 *, 0x187fc) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
            M2C_FIELD(arg0, Copy2 *, 0x23be0) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
        }
    }
}

void ResetMenuStorageMessage(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x23AA8) = 0x30;
    M2C_FIELD(arg0, Copy2 *, 0x23a94) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    M2C_FIELD(arg0, s32 *, 0x2C38) = 2;
    CheckMenuStorageNotifications(arg0, (u32) target_021a2b5d);
    SetMenuMessageTextExpanded(arg0 + 0x23E8, (s32) GetMessageString(&gMessageBank, 0x8016F));
}

