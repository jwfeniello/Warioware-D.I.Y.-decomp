/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSoundEditorPanelAnimation main_02047bac_usa_m2c_consensus_control_sweep_sp2p4_default_last_11_s
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define LoadSpriteTilesToVram target_0204d1b0
#define StartAnimationSimple target_0200d730
#define ResolveScriptVariableOperandU8 target_0204c6d4
#define UpdateAnimationTimer target_0200d814
#define SaveWidgetPositionAndReset target_0200ee98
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
extern u32 target_021cc99c;
u8 ResolveScriptVariableOperandU8(void **, u8 *, u32 *);
void StartAnimationSimple(void *, s32, s32);
void UpdateAnimationTimer(void *);
void SetControlVisibility(void *, s32);
void SaveWidgetPositionAndReset(void *);
void SetEntryAnimation(void *, s32, s32);
void LoadSpriteTilesToVram(void *, s32);

u8 UpdateSoundEditorPanelAnimation(void *arg0) {
    u8 sp0;
    void *temp_r0;
    void *temp_r0_2;
    void *temp_r2;

    if (M2C_FIELD(arg0, void **, 0x120) == NULL) {
        return 1U;
    }
    sp0 = 0;
    ResolveScriptVariableOperandU8((void **) arg0, &sp0, &target_021cc99c);
    switch (sp0) {
    case 0:
        SetControlVisibility(M2C_FIELD(arg0, void **, 0x120), 1);
        return 1U;
    case 1:
        SetControlVisibility(M2C_FIELD(arg0, void **, 0x120), 0);
        return 1U;
    case 2:
        SetEntryAnimation(M2C_FIELD(arg0, void **, 0x120), 0, 0);
        return 1U;
    case 3:
        SetEntryAnimation(M2C_FIELD(arg0, void **, 0x120), 0, 1);
        return 1U;
    case 4:
        SaveWidgetPositionAndReset(M2C_FIELD(arg0, void **, 0x120));
        UpdateAnimationTimer(M2C_FIELD(arg0, void **, 0x120) + 0x24);
        temp_r0 = M2C_FIELD(arg0, void **, 0x120);
        StartAnimationSimple(temp_r0 + 0x24, 0, (s32) (s16) (M2C_FIELD(M2C_FIELD(temp_r0, void **, 4), s16 *, 8) + 1));
        temp_r0_2 = M2C_FIELD(arg0, void **, 0x120);
        StartAnimationSimple(temp_r0_2 + 0x24, 8, (s32) M2C_FIELD(M2C_FIELD(temp_r0_2, void **, 4), s16 *, 8));
        temp_r2 = M2C_FIELD(arg0, void **, 0x120);
        M2C_FIELD(temp_r2, u8 *, 0x2C) = (u8) (M2C_FIELD(temp_r2, u8 *, 0x2C) & ~2);
        return 0U;
    case 5:
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x120), s32 *, 0xF4) = 0;
        return 1U;
    case 6:
        M2C_FIELD(arg0, u8 *, 0xE4) = (u8) (M2C_FIELD(arg0, u8 *, 0xE4) | 2);
        return 1U;
    case 7:
        M2C_FIELD(arg0, u8 *, 0xE4) = (u8) (M2C_FIELD(arg0, u8 *, 0xE4) & ~2);
        return 1U;
    case 8:
        SetControlVisibility(M2C_FIELD(arg0, void **, 0x120), 1);
        SetEntryAnimation(M2C_FIELD(arg0, void **, 0x120), 0, 0);
        LoadSpriteTilesToVram(arg0, 0);
        return 1U;
    case 9:
        SetControlVisibility(M2C_FIELD(arg0, void **, 0x120), 1);
        SetEntryAnimation(M2C_FIELD(arg0, void **, 0x120), 0, 0);
        LoadSpriteTilesToVram(arg0, 1);
        return 1U;
    case 10:
        SetControlVisibility(M2C_FIELD(arg0, void **, 0x120), 1);
        SetEntryAnimation(M2C_FIELD(arg0, void **, 0x120), 0, 2);
        LoadSpriteTilesToVram(arg0, 2);
        return 1U;
    default:
        return 0U;
    }
}

