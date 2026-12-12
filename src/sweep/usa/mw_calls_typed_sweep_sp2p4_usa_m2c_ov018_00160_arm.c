/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ToggleSongOptionButton ov018_021ef248_usa_m2c_sweep_sp2p4_byte
#define SetControlVisibility target_0200ea20
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define ActivateButtonAndPlaySound target_02037bd4
#define AnimatePromptTextFromTable target_02037cf8
#define gMusicSong target_021a2c1c
#define GetCurrentSoundSelectionValue target_021f78e4
#define SaveSongUndoSnapshot target_021f4584
#define IsSoundOptionFlag3Clear target_021f7a04
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 SetControlVisibility();
 MoveWidgetToAbsolutePositionAlt();
 ActivateButtonAndPlaySound();
 AnimatePromptTextFromTable();
 SaveSongUndoSnapshot();
extern u8 *gMusicSong;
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
        *gMusicSong = 0;
        SetControlVisibility(((void *)arg0) + 0xDA14, 1);
        SetControlVisibility(((void *)arg0) + 0xDB84, 0);
        MoveWidgetToAbsolutePositionAlt(((void *)arg0) + 0xD5C4, 0xA2, -0x15, 8, 4);
    } else {
        ActivateButtonAndPlaySound(arg0, arg1, 0, 1, 0);
        AnimatePromptTextFromTable(arg0, arg1, 0, 0);
        *gMusicSong = 1;
        SetControlVisibility(((void *)arg0) + 0xDA14, 0);
        SetControlVisibility(((void *)arg0) + 0xDB84, 1);
        MoveWidgetToAbsolutePositionAlt(((void *)arg0) + 0xD5C4, 0xA2, 0xB, 8, 4);
    }
    M2C_FIELD(arg0, s32 *, 0x1C5E8) = GetCurrentSoundSelectionValue(arg0);
}

