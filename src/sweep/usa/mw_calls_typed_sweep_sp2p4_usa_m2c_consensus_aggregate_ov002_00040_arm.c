/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestoreDisplayAndClearCallback ov002_021e2ab0_usa_m2c_consensus_sweep_sp2p4_aggregate
#define SelectMenuCategoryAndLoad ov002_021e3338_usa_m2c_consensus_sweep_sp2p4_aggregate
#define SelectFourOptionMenuEntryVisual ov002_021e3500_usa_m2c_consensus_sweep_sp2p4_aggregate
#define ShowEntryBadgeAndScore ov002_021e3e5c_usa_m2c_consensus_sweep_sp2p4_aggregate
#define SeekControlAnimationToEnd target_0200e360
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
extern M2C_UNK target_020c94f4;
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
    M2C_FIELD(arg1, Copy2 *, 0xb4) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    M2C_FIELD(&target_020c94f4, s32 *, 0x114) = (s32) (M2C_FIELD(&target_020c94f4, s32 *, 0x114) & ~1);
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
    M2C_FIELD(arg1, Copy2 *, 0xb4) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
}

void SelectFourOptionMenuEntryVisual(s32 arg0, void *arg1) {
    SelectFourOptionMenuEntry((void *) arg0, target_021a2bdc, 1);
    SetAnimationActive(arg0 + 0x10704, 0);
    SeekControlAnimationToEnd(arg0 + 0x10704);
    SetControlVisibility(arg0 + 0x10704, 0);
    SeekControlAnimationToEnd(arg0 + 0x10874);
    M2C_FIELD(arg1, Copy2 *, 0xac) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    M2C_FIELD(arg1, Copy2 *, 0xb4) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
}

void ShowEntryBadgeAndScore(void *arg0, void *arg1) {
    M2C_FIELD(arg0, u8 *, 0x2DC52) = (u8) (M2C_FIELD(arg0, u8 *, 0x2DC52) | 0x40);
    ShowEntryScoreDigits(arg0, 1);
    SetUpMenuEntryBadge(arg0);
    M2C_FIELD(arg1, Copy2 *, 0xb4) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
}

