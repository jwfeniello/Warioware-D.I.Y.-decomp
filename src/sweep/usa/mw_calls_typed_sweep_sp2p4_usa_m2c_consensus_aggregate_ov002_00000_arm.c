/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowSceneGridMenuScreen ov002_021dffc8_usa_m2c_consensus_sweep_sp2p4_aggregate
#define ShowFourOptionMenuScreen ov002_021e1d00_usa_m2c_consensus_sweep_sp2p4_aggregate
#define SetControlVisibility target_0200ea20
#define SetMenuDisplayStateAndZoom target_021e66e0
#define LoadMenuScreenBackgrounds target_021e69a8
#define ShowControlWithParams target_02012198
#define SceneInit_021e0124 target_021e0124
#define SelectMenuCategoryAndRefresh target_021e7088
#define SelectFourOptionMenuEntry target_021e7ba8
#define SortMenuEntriesByScore target_021eb5e4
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
extern u32 target_020c0b64;
void SetControlVisibility(void *, s32);
void ShowControlWithParams(void *, s32, s32, s32, u8);
void SceneInit_021e0124(void *);
void SetMenuDisplayStateAndZoom(void *, u32, s32, s32);
void LoadMenuScreenBackgrounds(void *, u32, s32, s32);
void SelectMenuCategoryAndRefresh(void *, u32);
void SelectFourOptionMenuEntry(void *, s32, s32);
void SortMenuEntriesByScore(void *, void *, s32);

void ShowSceneGridMenuScreen(void *arg0) {
    M2C_FIELD(arg0, u32 *, 0x2DC44) = (u32) target_020c0b64;
    SceneInit_021e0124(arg0);
    SortMenuEntriesByScore(arg0, NULL, 0);
    ShowControlWithParams(arg0 + 0x2208C, 1, 0x10, 1, 1U);
    M2C_FIELD(arg0, Copy2 *, 0x22140) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    SetMenuDisplayStateAndZoom(arg0, target_020c0b64, 1, 1);
    LoadMenuScreenBackgrounds(arg0, target_020c0b64, 1, 1);
    SelectMenuCategoryAndRefresh(arg0, target_020c0b64);
}

void ShowFourOptionMenuScreen(void *arg0, void *arg1) {
    M2C_FIELD(arg1, Copy2 *, 0xb4) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    target_020c0b64 = 1;
    SetMenuDisplayStateAndZoom(arg0, 1U, 1, 1);
    LoadMenuScreenBackgrounds(arg0, target_020c0b64, 1, 1);
    SelectFourOptionMenuEntry(arg0, 0, 1);
    SetControlVisibility(arg0 + 0x275C, 0);
    M2C_FIELD(arg0, Copy2 *, 0x27b8) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    SetControlVisibility(arg0 + 0x3DC4, 0);
    M2C_FIELD(arg0, Copy2 *, 0x3e20) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
}

