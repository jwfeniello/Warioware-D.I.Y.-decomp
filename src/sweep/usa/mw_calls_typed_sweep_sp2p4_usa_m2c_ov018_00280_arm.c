/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectArrangementSlot ov018_021f6df4_usa_m2c_sweep_sp2p4_natural
#define SetEntryAnimation target_02011960
#define SetAnimationIfChanged target_0200aa6c
#define IsArrangementMode5 target_021f7928
#define PositionSoundPatternCursor target_021f3460
#define IsArrangementMode1 target_021f7940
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
 SetAnimationIfChanged();
 SetEntryAnimation();
 PositionSoundPatternCursor();
extern u32 target_021a2bf4;
extern u32 target_021a2bfc;
s32 IsArrangementMode5();
s32 IsArrangementMode1();

void SelectArrangementSlot(void *arg0, u32 arg1, M2C_UNK arg2) {
    if (IsArrangementMode5() != 0) {
        SetEntryAnimation((target_021a2bf4 * 0x170) + (arg0 + 0xE66C), 0, 0);
        target_021a2bf4 = arg1;
        SetEntryAnimation((arg1 * 0x170) + (arg0 + 0xE66C), 0, 1);
    } else {
        SetEntryAnimation((target_021a2bfc * 0x170) + (arg0 + 0xE66C), 0, 0);
        target_021a2bfc = arg1;
        SetEntryAnimation((arg1 * 0x170) + (arg0 + 0xE66C), 0, 1);
    }
    if ((IsArrangementMode1(arg0) == 0) && (IsArrangementMode5(arg0) == 0)) {
        SetAnimationIfChanged(arg0 + 0xDADC, 0x8E);
        SetAnimationIfChanged(arg0 + 0xDC4C, 0x91);
        M2C_FIELD(arg0, u8 *, 0xDA40) = (u8) (M2C_FIELD(arg0, u8 *, 0xDA40) | 4);
        M2C_FIELD(arg0, u8 *, 0xDBB0) = (u8) (M2C_FIELD(arg0, u8 *, 0xDBB0) | 4);
    }
    PositionSoundPatternCursor(arg0, arg2);
}

