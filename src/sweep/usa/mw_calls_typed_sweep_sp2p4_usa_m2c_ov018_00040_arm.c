/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleSoundEditorPasteNotes_021e6724 ov018_021e6724_usa_m2c_sweep_sp2p4_byte
#define ActivateSoundPanelControl ov018_021e6820_usa_m2c_sweep_sp2p4_byte
#define ActivateSoundEditorPanel ov018_021e687c_usa_m2c_sweep_sp2p4_byte
#define PlayAnimIfFlagSet ov018_021e6ce0_usa_m2c_sweep_sp2p4_byte
#define StartWidgetMotionAnimated target_0200f954
#define ActivateButtonAndPlaySound target_02037bd4
#define StartPanelScrollTracks target_021e01e4
#define SetSpriteAnimationIndex target_0200aa2c
#define RefreshScoreNoteSprites target_021ea7ec
#define AnimatePromptTextFromTable target_02037cf8
#define CopyTrackSettingsFromEditor target_021e973c
#define PlaySoundEditorOpenCloseSound target_021e9834
#define BackupSongNoteData target_021e9918
#define ClearMovedNotes target_021e99a8
#define PasteSelectedNotes target_021e9dac
#define RevertPendingScoreEdit target_021e9fbc
#define ShowEditorPromptMessage target_021ea080
#define ClearScoreSelection target_021ea0ec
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
 SetSpriteAnimationIndex();
 StartWidgetMotionAnimated();
 ActivateButtonAndPlaySound();
 AnimatePromptTextFromTable();
 StartPanelScrollTracks();
 CopyTrackSettingsFromEditor();
 PlaySoundEditorOpenCloseSound();
 BackupSongNoteData();
 ClearMovedNotes();
 PasteSelectedNotes();
 RevertPendingScoreEdit();
 ShowEditorPromptMessage();
 ClearScoreSelection();
 RefreshScoreNoteSprites();
 target_021eac94();
extern s32 target_021a2c48;

void HandleSoundEditorPasteNotes_021e6724(void *arg0, void *arg1) {
    ActivateButtonAndPlaySound(arg0, arg1, 0U, 1, 0);
    AnimatePromptTextFromTable(arg0, arg1, 0, 0);
    CopyTrackSettingsFromEditor(arg0);
    PlaySoundEditorOpenCloseSound(arg0);
    PasteSelectedNotes(arg0);
    ClearMovedNotes(arg0);
    RefreshScoreNoteSprites(arg0);
    target_021eac94(arg0);
    M2C_FIELD(arg0, s32 *, 0x2B744) = 0;
    StartWidgetMotionAnimated(((void *)arg0) + 0x3FAC);
    M2C_FIELD(arg0, u8 *, 0x3FD8) = (u8) (M2C_FIELD(arg0, u8 *, 0x3FD8) & ~1);
    M2C_FIELD(arg0, u8 *, 0x4148) = (u8) (M2C_FIELD(arg0, u8 *, 0x4148) & ~1);
    M2C_FIELD(arg0, u8 *, 0x42B8) = (u8) (M2C_FIELD(arg0, u8 *, 0x42B8) & ~1);
    M2C_FIELD(arg0, u8 *, 0x3E68) = (u8) ((M2C_FIELD(arg0, u8 *, 0x3E68) & ~1) | 1);
    ClearScoreSelection(arg0);
    M2C_FIELD(arg0, s32 *, 0x2B774) = 0;
    StartPanelScrollTracks(arg0);
    SetSpriteAnimationIndex(((void *)arg0) + 0x51F4, (s16) ((target_021a2c48 * 3) + 0x114));
}

void ActivateSoundPanelControl(void *arg0, void *arg1) {
    ActivateButtonAndPlaySound(arg0, arg1, 0U, 1, 0);
    RevertPendingScoreEdit(arg0);
    StartWidgetMotionAnimated(((void *)arg0) + 0x411C);
    M2C_FIELD(arg0, u8 *, 0x4148) = (u8) (M2C_FIELD(arg0, u8 *, 0x4148) & ~1);
    M2C_FIELD(arg0, s32 *, 0x2B774) = 0;
    StartPanelScrollTracks(arg0);
}

void ActivateSoundEditorPanel(void *arg0, void *arg1) {
    ActivateButtonAndPlaySound(arg0, arg1, 0U, 1, 0);
    BackupSongNoteData(arg0);
    ShowEditorPromptMessage(arg0);
    RefreshScoreNoteSprites(arg0);
    target_021eac94(arg0);
    StartWidgetMotionAnimated(((void *)arg0) + 0x428C);
    M2C_FIELD(arg0, u8 *, 0x42B8) = (u8) (M2C_FIELD(arg0, u8 *, 0x42B8) & ~1);
    M2C_FIELD(arg0, s32 *, 0x2B774) = 0;
    StartPanelScrollTracks(arg0);
}

void PlayAnimIfFlagSet(void *arg0) {
    if (((u32) (M2C_FIELD(arg0, u8 *, 0x4B8D) << 0x19) >> 0x1F) == 0) {
        return;
    }
    SetSpriteAnimationIndex(((void *)arg0) + 0x4F14, 0x110);
}

