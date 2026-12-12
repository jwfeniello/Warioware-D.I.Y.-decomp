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
#define GetMessageString target_0200c3cc
#define RequestSceneMode target_02002298
#define SetMenuMessageTextExpanded target_02043ae4
#define CheckMenuStorageNotifications target_021e3b8c
#define SetupMenuSpriteTilemap target_021e5fcc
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
extern M2C_UNK target_020ca010;
extern M2C_UNK target_021a0af8;
extern M2C_UNK target_021a0b34;
extern M2C_UNK target_021cc990;
extern s16 target_021a2b76;
extern s32 target_021a2760;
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
    SetMenuMessageTextExpanded(arg0 + 0x23E8, (s32) GetMessageString(&target_021a2760, 0x8016F));
}

