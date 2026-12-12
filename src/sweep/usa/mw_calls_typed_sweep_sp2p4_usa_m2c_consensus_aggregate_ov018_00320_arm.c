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

