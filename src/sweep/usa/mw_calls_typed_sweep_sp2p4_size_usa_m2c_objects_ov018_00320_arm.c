/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowSoundSelectionPrompt_021f8ac0 ov018_021f8ac0_usa_m2c_objects_sweep_sp2p4_args_s
#define SetControlVisibility target_0200ea20
#define ConfigurePromptWindow_0203812c target_0203812c
#define SetSelectionPromptLayout target_02038880
#define GetMessageString target_0200c3cc
#define DynamicCast target_020b6384
#define HideSoundOptionControls target_021f99f8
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
M2C_UNK SetControlVisibility();
M2C_UNK ConfigurePromptWindow_0203812c();
M2C_UNK SetSelectionPromptLayout();
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020c0544;
extern M2C_UNK target_020c165c;
extern M2C_UNK target_021a2760;
extern M2C_UNK target_0220c3dc;
extern M2C_UNK target_0220c4b4;
s32 GetMessageString();
void * DynamicCast();
void HideSoundOptionControls();

void ShowSoundSelectionPrompt_021f8ac0(void *arg0) {
    void *var_r4;

    var_r4 = M2C_FIELD(arg0, void **, 8);
    if (var_r4 != NULL) {
        var_r4 = DynamicCast(var_r4, &target_020c0544, &target_020c165c, -1);
    }
    HideSoundOptionControls(arg0);
    if (var_r4 != NULL) {
        SetSelectionPromptLayout(var_r4, 1, 0, 0x1E, 0x15, 4, 2, 0x18, 4, M2C_FIELD(arg0, s32 *, 0xE8), GetMessageString(&target_021a2760, M2C_FIELD(arg0, s32 *, 0x100)), (s32) M2C_FIELD(arg0, u16 *, 0xE2), 6, 1, 6, 0xB, 0xC);
        ConfigurePromptWindow_0203812c(var_r4, arg0 + 0x104, M2C_FIELD(&target_0220c4b4, const Copy2 *, 0x0), M2C_FIELD(&target_0220c3dc, const Copy2 *, 0xb8), M2C_FIELD(&target_0220c3dc, const Copy2 *, 0xe8), M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
        SetControlVisibility(arg0 + 0x1DC, 1);
    }
}

