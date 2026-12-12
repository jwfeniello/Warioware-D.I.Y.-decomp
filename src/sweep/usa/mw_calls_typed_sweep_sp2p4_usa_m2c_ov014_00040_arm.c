/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateRecordTabModeControls ov014_021e1a10_usa_m2c_sweep_sp2p4_byte
#define UpdateRecordTabSelection ov014_021e1ad0_usa_m2c_sweep_sp2p4_byte
#define RefreshRecordTabSlots ov014_021e1b2c_usa_m2c_sweep_sp2p4_byte
#define DrawSceneEditTextLabels_021e1dd8 ov014_021e1dd8_usa_m2c_sweep_sp2p4_byte
#define SetControlVisibility target_0200ea20
#define SetAnimationActive target_0200ee2c
#define MoveControlToControl target_0200ef78
#define DrawSpriteText_0203753c target_0203753c
#define DrawSpriteText_0203779c target_0203779c
#define RefreshRecordTabControls_021e21d4 target_021e21d4
#define IsRecordSlotUsed target_021e2330
#define CountEmptyRecordSlots target_021e25a4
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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
 SetControlVisibility();
 SetAnimationActive();
 MoveControlToControl();
 DrawSpriteText_0203753c();
 DrawSpriteText_0203779c();
 target_021e1b2c();
 RefreshRecordTabControls_021e21d4();
extern M2C_UNK target_021a0a38;
extern M2C_UNK target_021cad24;
extern s32 target_021a2c10;
extern s32 target_021a2c18;
extern s32 target_021a2c24;
extern s32 target_021a2c28;
s32 IsRecordSlotUsed();
s32 CountEmptyRecordSlots();

void UpdateRecordTabModeControls(void *arg0) {
    switch (target_021a2c10) {
    case 0:
        SetControlVisibility(((void *)arg0) + 0x3D2C, 1);
        MoveControlToControl(((void *)arg0) + 0x4984, (target_021a2c28 * 0x170) + (((void *)arg0) + 0x3E04));
        SetControlVisibility(((void *)arg0) + 0x4AF4, 0);
        SetControlVisibility(((void *)arg0) + 0x4EAC, 0);
        break;
    case 1:
        SetControlVisibility(((void *)arg0) + 0x3D2C, 0);
        SetControlVisibility(((void *)arg0) + 0x4AF4, 1);
        SetControlVisibility(((void *)arg0) + 0x4EAC, 0);
        break;
    }
    target_021e1b2c(arg0);
}

void UpdateRecordTabSelection(void *arg0) {
    s32 var_r3;

    var_r3 = target_021a2c18;
    switch (target_021a2c10) {
    case 1:
        var_r3 = 5;
        break;
    case 0:
        var_r3 = 1;
        break;
    }
    if (target_021a2c18 == var_r3) {
        return;
    }
    target_021a2c18 = var_r3;
    SetAnimationActive(((void *)arg0) + 0x66C4, 0);
}

void RefreshRecordTabSlots(void *arg0) {
    s32 var_r1;
    s32 var_r1_2;
    s32 var_r1_3;
    s32 var_r5;

    switch (target_021a2c10) {
    case 0:
        if (IsRecordSlotUsed(arg0, M2C_FIELD(&target_021cad24, M2C_UNK **, 0xB2C), target_021a2c28) == 0) {
            var_r5 = 1;
        } else {
            var_r5 = 0;
        }
        SetControlVisibility(((void *)arg0) + 0x3094, var_r5);
        if (var_r5 == 0) {
            var_r1 = 1;
        } else {
            var_r1 = 0;
        }
        SetControlVisibility(((void *)arg0) + 0x344C, var_r1);
        SetControlVisibility(((void *)arg0) + 0x316C, var_r5);
        SetControlVisibility(((void *)arg0) + 0x32DC, var_r5);
        if (target_021a2c24 != 1) {
            var_r1_2 = 1;
        } else {
            var_r1_2 = 0;
        }
        SetControlVisibility(((void *)arg0) + 0x3804, var_r1_2);
        if (CountEmptyRecordSlots(arg0) > 0) {
            var_r1_3 = 1;
        } else {
            var_r1_3 = 0;
        }
        SetControlVisibility(((void *)arg0) + 0x3694, var_r1_3);
        SetControlVisibility(((void *)arg0) + 0x3974, 0);
        break;
    case 1:
        SetControlVisibility(((void *)arg0) + 0x3094, 0);
        SetControlVisibility(((void *)arg0) + 0x344C, 1);
        SetControlVisibility(((void *)arg0) + 0x3804, 0);
        SetControlVisibility(((void *)arg0) + 0x3694, 0);
        SetControlVisibility(((void *)arg0) + 0x3974, 0);
        break;
    }
    RefreshRecordTabControls_021e21d4(arg0);
}

void DrawSceneEditTextLabels_021e1dd8(void *arg0) {
    void *temp_r4;

    temp_r4 = M2C_FIELD(&target_021cad24, void **, 0xB2C);
    M2C_FIELD(temp_r4, s8 *, 0x34) = 0;
    DrawSpriteText_0203779c(((void *)arg0) + 0x4BCC, ((void *)temp_r4) + 0x1C, &target_021a0a38, 0x12, 2, 3);
    DrawSpriteText_0203753c(((void *)arg0) + 0x619C, ((void *)temp_r4) + 0x1C);
}

