/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowSongGeneratorOptionPrompt1 ov018_021f8d38_usa_m2c_stackargs_objects_sweep_sp2p4_args_s
#define ShowSongGeneratorOptionPrompt2 ov018_021f8fe4_usa_m2c_stackargs_objects_sweep_sp2p4_args_s
#define ShowSongGeneratorOptionPrompt3 ov018_021f92bc_usa_m2c_stackargs_objects_sweep_sp2p4_both_s
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define DynamicCast target_020b6384
#define GetMessageString target_0200c3cc
#define SetSelectionPromptLayout target_02038880
#define HideSoundOptionControls target_021f99f8
#define ConfigurePromptPositions_0203822c target_0203822c
#define EnableButtonAndRefresh target_0200e47c
#define RestartControlAnimation target_0200f274
#define SetWidgetListVisibility target_020116a4
#define UpdateEditorAnimationE8 target_02011910
#define ConfigurePromptWindow_020386ec target_020386ec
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
extern M2C_UNK target_0220c45c;
extern M2C_UNK target_0220c474;
extern M2C_UNK target_0220c4cc;
extern s32 target_020c0544;
extern s32 target_020c165c;
extern s32 target_021a2760;
s32 DynamicCast();
s8 * GetMessageString();
void EnableButtonAndRefresh();
void SetControlVisibility();
void RestartControlAnimation();
void SetWidgetListVisibility();
void UpdateEditorAnimationE8();
void SetEntryAnimation();
void ConfigurePromptPositions_0203822c();
void ConfigurePromptWindow_020386ec();
void SetSelectionPromptLayout();
void HideSoundOptionControls();

void ShowSongGeneratorOptionPrompt1(void *arg0) {
    s16 outgoing_30;
    s32 outgoing_2c;
    s32 outgoing_28;
    s32 outgoing_24;
    s32 outgoing_20;
    s32 outgoing_1c;
    s32 outgoing_18;
    void *outgoing_14;
    u16 outgoing_10;
    u16 outgoing_c;
    s16 outgoing_8;
    s16 outgoing_4;
    u16 outgoing_0;
    s32 *var_r4;
    s8 *temp_r0;

    var_r4 = M2C_FIELD(arg0, s32 **, 8);
    if (var_r4 != NULL) {
        var_r4 = (s32 *) DynamicCast(var_r4, &target_020c0544, &target_020c165c, -1);
    }
    HideSoundOptionControls(arg0);
    if (var_r4 != NULL) {
        temp_r0 = GetMessageString(&target_021a2760, M2C_FIELD(arg0, s32 *, 0x100) + 1);
        outgoing_0 = 0x15;
        outgoing_4 = 4;
        outgoing_8 = 2;
        outgoing_c = 0x18;
        outgoing_10 = 4;
        outgoing_14 = M2C_FIELD(arg0, s32 *, 0xE8);
        outgoing_18 = temp_r0;
        outgoing_1c = (s32) M2C_FIELD(arg0, u16 *, 0xE2);
        outgoing_20 = 6;
        outgoing_24 = 1;
        outgoing_28 = 6;
        outgoing_2c = 0xB;
        outgoing_30 = 0xC;
        SetSelectionPromptLayout(var_r4, 1, 0, 0x1EU, outgoing_0, outgoing_4, outgoing_8, outgoing_c, outgoing_10, outgoing_14, outgoing_18, outgoing_1c, outgoing_20, outgoing_24, outgoing_28, outgoing_2c, outgoing_30);
        outgoing_0 = M2C_FIELD(&target_0220c3dc, s32 *, 0x60);
        outgoing_4 = M2C_FIELD(&target_0220c3dc, s32 *, 0x64);
        outgoing_8 = M2C_FIELD(&target_0220c3dc, s32 *, 0xA0);
        outgoing_c = M2C_FIELD(&target_0220c3dc, s32 *, 0xA4);
        outgoing_10 = M2C_FIELD(&target_020bfc00, s32 *, 0);
        outgoing_14 = M2C_FIELD(&target_020bfc00, s32 *, 4);
        ConfigurePromptPositions_0203822c(var_r4, (s32) (arg0 + 0x104), M2C_FIELD(&target_0220c4cc, const Copy2 *, 0x0), M2C_FIELD(&target_0220c3dc, const Copy2 *, 0x60), M2C_FIELD(&target_0220c3dc, const Copy2 *, 0xa0), M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
        SetControlVisibility(arg0 + 0x9E4, 1);
        SetControlVisibility(arg0 + 0x2B74, 1);
        SetControlVisibility(arg0 + 0x2C4C, 1);
        SetControlVisibility(arg0 + 0x2DBC, 1);
        SetControlVisibility(arg0 + 0x2F2C, 1);
        SetControlVisibility(arg0 + 0x309C, 1);
        SetControlVisibility(arg0 + 0x320C, 0);
        SetControlVisibility(arg0 + 0x337C, 0);
        SetEntryAnimation(arg0 + 0x2C4C, 0, (s32) M2C_FIELD(arg0, u16 *, 0xE4));
        SetEntryAnimation(arg0 + 0x2DBC, 1, (s32) M2C_FIELD(arg0, u16 *, 0xE4));
        SetEntryAnimation(arg0 + 0x2F2C, 2, (s32) M2C_FIELD(arg0, u16 *, 0xE4));
        SetEntryAnimation(arg0 + 0x309C, 0, M2C_FIELD(arg0, u16 *, 0xE4) + 1);
    }
}

void ShowSongGeneratorOptionPrompt2(void *arg0) {
    s16 outgoing_30;
    s32 outgoing_2c;
    s32 outgoing_28;
    s32 outgoing_24;
    s32 outgoing_20;
    s32 outgoing_1c;
    s32 outgoing_18;
    void *outgoing_14;
    u16 outgoing_10;
    u16 outgoing_c;
    s16 outgoing_8;
    s16 outgoing_4;
    u16 outgoing_0;
    s32 *var_r4;
    s8 *temp_r0;

    var_r4 = M2C_FIELD(arg0, s32 **, 8);
    if (var_r4 != NULL) {
        var_r4 = (s32 *) DynamicCast(var_r4, &target_020c0544, &target_020c165c, -1);
    }
    HideSoundOptionControls(arg0);
    if (var_r4 != NULL) {
        temp_r0 = GetMessageString(&target_021a2760, M2C_FIELD(arg0, s32 *, 0x100) + 2);
        outgoing_0 = 0x15;
        outgoing_4 = 4;
        outgoing_8 = 2;
        outgoing_c = 0x18;
        outgoing_10 = 4;
        outgoing_14 = M2C_FIELD(arg0, s32 *, 0xE8);
        outgoing_18 = temp_r0;
        outgoing_1c = (s32) M2C_FIELD(arg0, u16 *, 0xE2);
        outgoing_20 = 6;
        outgoing_24 = 1;
        outgoing_28 = 6;
        outgoing_2c = 0xB;
        outgoing_30 = 0xC;
        SetSelectionPromptLayout(var_r4, 1, 0, 0x1EU, outgoing_0, outgoing_4, outgoing_8, outgoing_c, outgoing_10, outgoing_14, outgoing_18, outgoing_1c, outgoing_20, outgoing_24, outgoing_28, outgoing_2c, outgoing_30);
        outgoing_0 = M2C_FIELD(&target_0220c3dc, s32 *, 0x90);
        outgoing_4 = M2C_FIELD(&target_0220c3dc, s32 *, 0x94);
        outgoing_8 = M2C_FIELD(&target_0220c3dc, s32 *, 0x88);
        outgoing_c = M2C_FIELD(&target_0220c3dc, s32 *, 0x8C);
        outgoing_10 = M2C_FIELD(&target_020bfc00, s32 *, 0);
        outgoing_14 = M2C_FIELD(&target_020bfc00, s32 *, 4);
        ConfigurePromptPositions_0203822c(var_r4, (s32) (arg0 + 0x104), M2C_FIELD(&target_0220c474, const Copy2 *, 0x0), M2C_FIELD(&target_0220c3dc, const Copy2 *, 0x90), M2C_FIELD(&target_0220c3dc, const Copy2 *, 0x88), M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
        SetControlVisibility(arg0 + 0x135C, 1);
        SetControlVisibility(arg0 + 0x2B74, 1);
        SetControlVisibility(arg0 + 0x2C4C, 1);
        SetControlVisibility(arg0 + 0x2DBC, 1);
        SetControlVisibility(arg0 + 0x2F2C, 1);
        SetControlVisibility(arg0 + 0x309C, 1);
        SetControlVisibility(arg0 + 0x320C, 1);
        SetControlVisibility(arg0 + 0x337C, 0);
        SetEntryAnimation(arg0 + 0x2C4C, 0, (s32) M2C_FIELD(arg0, u16 *, 0xE4));
        SetEntryAnimation(arg0 + 0x2DBC, 0, (s32) M2C_FIELD(arg0, u16 *, 0xE4));
        SetEntryAnimation(arg0 + 0x2F2C, 1, (s32) M2C_FIELD(arg0, u16 *, 0xE4));
        SetEntryAnimation(arg0 + 0x309C, 0, M2C_FIELD(arg0, u16 *, 0xE4) + 1);
        SetEntryAnimation(arg0 + 0x320C, 1, M2C_FIELD(arg0, u16 *, 0xE4) + M2C_FIELD(arg0, u8 *, 0x350C));
    }
}

void ShowSongGeneratorOptionPrompt3(void *arg0) {
    s16 outgoing_30;
    s32 outgoing_2c;
    s32 outgoing_28;
    s32 outgoing_24;
    s32 outgoing_20;
    s32 outgoing_1c;
    s32 outgoing_18;
    void *outgoing_14;
    u16 outgoing_10;
    u16 outgoing_c;
    s16 outgoing_8;
    s16 outgoing_4;
    u16 outgoing_0;
    s32 *var_r4;
    s8 *temp_r0;

    var_r4 = M2C_FIELD(arg0, s32 **, 8);
    if (var_r4 != NULL) {
        var_r4 = (s32 *) DynamicCast(var_r4, &target_020c0544, &target_020c165c, -1);
    }
    HideSoundOptionControls(arg0);
    if (var_r4 != NULL) {
        temp_r0 = GetMessageString(&target_021a2760, M2C_FIELD(arg0, s32 *, 0x100) + 3);
        outgoing_0 = 0xC;
        outgoing_4 = 0xA;
        outgoing_8 = 8;
        outgoing_c = 0xC;
        outgoing_10 = 6;
        outgoing_14 = M2C_FIELD(arg0, s32 *, 0xE8);
        outgoing_18 = temp_r0;
        outgoing_1c = (s32) M2C_FIELD(arg0, u16 *, 0xE2);
        outgoing_20 = 0;
        outgoing_24 = 1;
        outgoing_28 = 2;
        outgoing_2c = 0xB;
        outgoing_30 = 0xC;
        SetSelectionPromptLayout(var_r4, 8, 6, 0x10U, outgoing_0, outgoing_4, outgoing_8, outgoing_c, outgoing_10, outgoing_14, outgoing_18, outgoing_1c, outgoing_20, outgoing_24, outgoing_28, outgoing_2c, outgoing_30);
        ConfigurePromptWindow_020386ec(var_r4, arg0 + 0x104, M2C_FIELD(&target_0220c45c, const Copy2 *, 0x0));
        SetControlVisibility(arg0 + 0x2124, 1);
        SetWidgetListVisibility(arg0 + 0x2124, 0);
        if (M2C_FIELD(arg0, u8 *, 0x650) == 0) {
            SetControlVisibility(arg0 + 0x236C, 1);
            UpdateEditorAnimationE8(arg0 + 0x236C);
            M2C_FIELD(arg0, s32 *, 0x2460) = 0;
            SetControlVisibility(arg0 + 0x24DC, 1);
            SetEntryAnimation(arg0 + 0x24DC, 0, M2C_FIELD(arg0, u16 *, 0xE4) + M2C_FIELD(arg0, u8 *, 0x350C));
            EnableButtonAndRefresh(arg0 + 0x24DC);
            M2C_FIELD(arg0, Copy2 *, 0x2590) = M2C_FIELD(&target_0220c3dc, const Copy2 *, 0x38);
            M2C_FIELD(arg0, Copy2 *, 0x2180) = M2C_FIELD(&target_0220c3dc, const Copy2 *, 0x70);
            return;
        }
        SetControlVisibility(arg0 + 0x21FC, 1);
        RestartControlAnimation(arg0 + 0x2124, 0x78U);
        M2C_FIELD(arg0, Copy2 *, 0x21d8) = M2C_FIELD(&target_0220c3dc, const Copy2 *, 0x48);
    }
}

