/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PositionCreationModeTabControls ov012_021e9280_usa_m2c_sweep_sp2p4_natural
#define UpdateCreationModeTabText ov012_021e9b10_usa_m2c_sweep_sp2p4_byte
#define GetMessageString target_0200c3cc
#define SetControlVisibility target_0200ea20
#define MoveControlToControl target_0200ef78
#define MoveSpriteToObjectPos target_0200f144
#define SetEntryAnimation target_02011960
#define ResetScrollState target_02017330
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
 MoveControlToControl();
 MoveSpriteToObjectPos();
 SetEntryAnimation();
 ResetScrollState();
extern M2C_UNK target_021a2760;
extern s32 target_021a2bd4;
extern s32 target_021a2ca4;
extern s32 target_021a2ca8;
s32 GetMessageString();

void PositionCreationModeTabControls(void *arg0, s32 arg1) {
    s32 var_r1;

    if (arg1 != 0) {
        MoveControlToControl(arg0 + 0x17C54, (target_021a2ca4 * 0x170) + (arg0 + 0x17974));
    } else {
        MoveSpriteToObjectPos(arg0 + 0x17C54, (target_021a2ca4 * 0x170) + (arg0 + 0x17974), 8, 4);
    }
    SetEntryAnimation(arg0 + 0x17C54, target_021a2ca4, 0);
    if (target_021a2ca4 == 1) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    SetControlVisibility(arg0 + 0x1DBB4, var_r1);
}

void UpdateCreationModeTabText(void *arg0) {
    s16 temp_r0;
    s32 var_r0;

    temp_r0 = M2C_FIELD(arg0, s16 *, 0x296A);
    switch (temp_r0) {
    default:
        break;
    case 0:
        if (target_021a2ca8 != 0) {
            var_r0 = 1;
        } else {
            var_r0 = 0;
        }
        M2C_FIELD(arg0, s32 *, 0x2324) = GetMessageString(&target_021a2760, var_r0 + 0xB0005);
        break;
    case 1:
        M2C_FIELD(arg0, s32 *, 0x2324) = GetMessageString(&target_021a2760, 0xB0009);
        break;
    case 2:
        M2C_FIELD(arg0, s32 *, 0x2324) = GetMessageString(&target_021a2760, target_021a2ca4 + 0xB0000);
        break;
    case 3:
        M2C_FIELD(arg0, s32 *, 0x2324) = GetMessageString(&target_021a2760, target_021a2bd4 + 0xB0007);
        break;
    }
    ResetScrollState(((void *)arg0) + 0x22E4);
    M2C_FIELD(arg0, s8 *, 0x2334) = 1;
}

