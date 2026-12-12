/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ToggleSongOptionButton ov018_021ef248_usa_m2c_sweep_sp2p4_byte
#define SetControlVisibility target_0200ea20
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define ActivateButtonAndPlaySound target_02037bd4
#define AnimatePromptTextFromTable target_02037cf8
#define GetCurrentSoundSelectionValue target_021f78e4
#define SaveSongUndoSnapshot target_021f4584
#define IsSoundOptionFlag3Clear target_021f7a04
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
 MoveWidgetToAbsolutePositionAlt();
 ActivateButtonAndPlaySound();
 AnimatePromptTextFromTable();
 SaveSongUndoSnapshot();
extern u8 *target_021a2c1c;
s32 GetCurrentSoundSelectionValue();
s32 IsSoundOptionFlag3Clear();

void ToggleSongOptionButton(void *arg0, void *arg1) {
    if (IsSoundOptionFlag3Clear() == 0) {
        return;
    }
    SaveSongUndoSnapshot(arg0);
    if (GetCurrentSoundSelectionValue(arg0) != 0) {
        ActivateButtonAndPlaySound(arg0, arg1, 0, 3, 0);
        AnimatePromptTextFromTable(arg0, arg1, 1, 0);
        *target_021a2c1c = 0;
        SetControlVisibility(((void *)arg0) + 0xDA14, 1);
        SetControlVisibility(((void *)arg0) + 0xDB84, 0);
        MoveWidgetToAbsolutePositionAlt(((void *)arg0) + 0xD5C4, 0xA2, -0x15, 8, 4);
    } else {
        ActivateButtonAndPlaySound(arg0, arg1, 0, 1, 0);
        AnimatePromptTextFromTable(arg0, arg1, 0, 0);
        *target_021a2c1c = 1;
        SetControlVisibility(((void *)arg0) + 0xDA14, 0);
        SetControlVisibility(((void *)arg0) + 0xDB84, 1);
        MoveWidgetToAbsolutePositionAlt(((void *)arg0) + 0xD5C4, 0xA2, 0xB, 8, 4);
    }
    M2C_FIELD(arg0, s32 *, 0x1C5E8) = GetCurrentSoundSelectionValue(arg0);
}

