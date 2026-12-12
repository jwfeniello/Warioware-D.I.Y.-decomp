/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowSoundSelectionPrompt_021f8ac0 ov018_021f8ac0_usa_m2c_objects_sweep_sp2p4_args_s
#define SetControlVisibility target_0200ea20
#define ConfigurePromptWindow_0203812c target_0203812c
#define SetSelectionPromptLayout target_02038880
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define DynamicCast target_020b6384
#define HideSoundOptionControls target_021f99f8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

typedef struct { u32 word[2]; } Copy2;
M2C_UNK SetControlVisibility();
M2C_UNK ConfigurePromptWindow_0203812c();
M2C_UNK SetSelectionPromptLayout();
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020c0544;
extern M2C_UNK target_020c165c;
extern M2C_UNK gMessageBank;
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
        SetSelectionPromptLayout(var_r4, 1, 0, 0x1E, 0x15, 4, 2, 0x18, 4, M2C_FIELD(arg0, s32 *, 0xE8), GetMessageString(&gMessageBank, M2C_FIELD(arg0, s32 *, 0x100)), (s32) M2C_FIELD(arg0, u16 *, 0xE2), 6, 1, 6, 0xB, 0xC);
        ConfigurePromptWindow_0203812c(var_r4, arg0 + 0x104, M2C_FIELD(&target_0220c4b4, const Copy2 *, 0x0), M2C_FIELD(&target_0220c3dc, const Copy2 *, 0xb8), M2C_FIELD(&target_0220c3dc, const Copy2 *, 0xe8), M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
        SetControlVisibility(arg0 + 0x1DC, 1);
    }
}

