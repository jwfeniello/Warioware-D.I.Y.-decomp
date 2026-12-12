/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestoreDisplayAndClearCallback ov002_021e2ab0_usa_m2c_consensus_sweep_sp2p4_aggregate
#define SelectMenuCategoryAndLoad ov002_021e3338_usa_m2c_consensus_sweep_sp2p4_aggregate
#define SelectFourOptionMenuEntryVisual ov002_021e3500_usa_m2c_consensus_sweep_sp2p4_aggregate
#define ShowEntryBadgeAndScore ov002_021e3e5c_usa_m2c_consensus_sweep_sp2p4_aggregate
#define gNoCallback target_020bfc00
#define SeekControlAnimationToEnd target_0200e360
#define gScreens target_020c94f4
#define SetControlVisibility target_0200ea20
#define SetAnimationActive target_0200ee2c
#define RestoreDisplaySettings target_02046a2c
#define SetUpMenuEntryBadge target_021e5fb0
#define SetMenuDisplayStateAndZoom target_021e66e0
#define LoadMenuScreenBackgrounds target_021e69a8
#define SelectFourOptionMenuEntry target_021e7ba8
#define SelectMenuCategory target_021e7d4c
#define SelectSingleMenuOption target_021e7f88
#define ShowEntryScoreDigits target_021eafa8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK gNoCallback;
extern M2C_UNK gScreens;
extern s32 target_021a2bdc;
extern s32 target_021a2c04;
u32 SeekControlAnimationToEnd(void *);
void SetControlVisibility(void *, s32);
void SetAnimationActive(void *, s32);
void RestoreDisplaySettings(void *);
void SetUpMenuEntryBadge(void *);
void SetMenuDisplayStateAndZoom(void *, u32, s32, s32);
void LoadMenuScreenBackgrounds(void *, u32, s32, s32);
void SelectFourOptionMenuEntry(void *, s32, s32);
void SelectMenuCategory(void *, s32, s32);
void SelectSingleMenuOption(void *, s32, s32);
void ShowEntryScoreDigits(void *, s32);

void RestoreDisplayAndClearCallback(void *arg0, void *arg1) {
    M2C_FIELD(arg1, Copy2 *, 0xb4) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
    M2C_FIELD(&gScreens, s32 *, 0x114) = (s32) (M2C_FIELD(&gScreens, s32 *, 0x114) & ~1);
    RestoreDisplaySettings(arg0 + 0x21C9C);
    M2C_FIELD(arg0, u8 *, 0x58) = (u8) (M2C_FIELD(arg0, u8 *, 0x58) & ~0x80);
}

void SelectMenuCategoryAndLoad(void *arg0, void *arg1) {
    SetMenuDisplayStateAndZoom(arg0, 2U, 0, 1);
    LoadMenuScreenBackgrounds(arg0, 2U, 0, 1);
    if (target_021a2bdc != 3) {
        target_021a2c04 = target_021a2bdc;
        SelectMenuCategory(arg0, 0, 1);
    } else {
        target_021a2c04 = 0;
        SelectSingleMenuOption(arg0, 0, 1);
    }
    SeekControlAnimationToEnd(arg0 + 0x1034C);
    SetAnimationActive(arg0 + 0x104BC, 0);
    SeekControlAnimationToEnd(arg0 + 0x104BC);
    SetControlVisibility(arg0 + 0x104BC, 0);
    M2C_FIELD(arg1, Copy2 *, 0xb4) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
}

void SelectFourOptionMenuEntryVisual(s32 arg0, void *arg1) {
    SelectFourOptionMenuEntry((void *) arg0, target_021a2bdc, 1);
    SetAnimationActive(arg0 + 0x10704, 0);
    SeekControlAnimationToEnd(arg0 + 0x10704);
    SetControlVisibility(arg0 + 0x10704, 0);
    SeekControlAnimationToEnd(arg0 + 0x10874);
    M2C_FIELD(arg1, Copy2 *, 0xac) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
    M2C_FIELD(arg1, Copy2 *, 0xb4) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
}

void ShowEntryBadgeAndScore(void *arg0, void *arg1) {
    M2C_FIELD(arg0, u8 *, 0x2DC52) = (u8) (M2C_FIELD(arg0, u8 *, 0x2DC52) | 0x40);
    ShowEntryScoreDigits(arg0, 1);
    SetUpMenuEntryBadge(arg0);
    M2C_FIELD(arg1, Copy2 *, 0xb4) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
}

