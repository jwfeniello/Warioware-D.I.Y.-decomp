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
#define CopyTrackSettingsFromEditor target_021e973c
#define RestoreSongNoteBackup target_021e9918
#define RefreshScoreNoteSprites target_021ea7ec
#define AnimatePromptTextFromTable target_02037cf8
#define PlaySoundEditorOpenCloseSound target_021e9834
#define ClearMovedNotes target_021e99a8
#define PasteSelectedNotes target_021e9dac
#define RevertPendingScoreEdit target_021e9fbc
#define ShowEditorPromptMessage target_021ea080
#define ClearScoreSelection target_021ea0ec
#define gMusicEditTrack target_021a2c48
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;

SetSpriteAnimationIndex();
StartWidgetMotionAnimated();
ActivateButtonAndPlaySound();
AnimatePromptTextFromTable();
StartPanelScrollTracks();
CopyTrackSettingsFromEditor();
PlaySoundEditorOpenCloseSound();
RestoreSongNoteBackup();
ClearMovedNotes();
PasteSelectedNotes();
RevertPendingScoreEdit();
ShowEditorPromptMessage();
ClearScoreSelection();
RefreshScoreNoteSprites();
target_021eac94();
extern s32 gMusicEditTrack;

/* Flags byte at +0x2c of the 0x170-byte control at `control`. */
#define CONTROL_FLAGS(control) (*(u8 *)(editor + (control) + 0x2C))
#define EDIT_MODE (*(s32 *)(editor + 0x2B744))

/* Button handler: saves the edited pattern (CopyTrackSettingsFromEditor),
 * drops the moved selection into the pattern, redraws the score, resets the
 * edit mode at 0x2b744, animates the control at 0x3fac, clears bit 0 of the
 * flags of the controls at 0x3fac, 0x411c and 0x428c and sets it on the one
 * at 0x3e3c, clears the selection and sets the track's sprite at 0x51f4. */
void HandleSoundEditorPasteNotes_021e6724(u8 *editor, void *button) {
    ActivateButtonAndPlaySound(editor, button, 0U, 1, 0);
    AnimatePromptTextFromTable(editor, button, 0, 0);
    CopyTrackSettingsFromEditor(editor);
    PlaySoundEditorOpenCloseSound(editor);
    PasteSelectedNotes(editor);
    ClearMovedNotes(editor);
    RefreshScoreNoteSprites(editor);
    target_021eac94(editor);
    EDIT_MODE = 0;
    StartWidgetMotionAnimated(editor + 0x3FAC);
    CONTROL_FLAGS(0x3FAC) &= ~1;
    CONTROL_FLAGS(0x411C) &= ~1;
    CONTROL_FLAGS(0x428C) &= ~1;
    CONTROL_FLAGS(0x3E3C) = (u8)((CONTROL_FLAGS(0x3E3C) & ~1) | 1);
    ClearScoreSelection(editor);
    *(s32 *)(editor + 0x2B774) = 0;
    StartPanelScrollTracks(editor);
    SetSpriteAnimationIndex(editor + 0x51F4, (s16)((gMusicEditTrack * 3) + 0x114));
}

/* Button handler: reverts the pending score edit, animates the control at
 * 0x411c and clears bit 0 of its flags. */
void ActivateSoundPanelControl(u8 *editor, void *button) {
    ActivateButtonAndPlaySound(editor, button, 0U, 1, 0);
    RevertPendingScoreEdit(editor);
    StartWidgetMotionAnimated(editor + 0x411C);
    CONTROL_FLAGS(0x411C) &= ~1;
    *(s32 *)(editor + 0x2B774) = 0;
    StartPanelScrollTracks(editor);
}

/* Button handler: saves the note data (RestoreSongNoteBackup), shows a prompt,
 * redraws the score, animates the control at 0x428c and clears bit 0 of its
 * flags. */
void ActivateSoundEditorPanel(u8 *editor, void *button) {
    ActivateButtonAndPlaySound(editor, button, 0U, 1, 0);
    RestoreSongNoteBackup(editor);
    ShowEditorPromptMessage(editor);
    RefreshScoreNoteSprites(editor);
    target_021eac94(editor);
    StartWidgetMotionAnimated(editor + 0x428C);
    CONTROL_FLAGS(0x428C) &= ~1;
    *(s32 *)(editor + 0x2B774) = 0;
    StartPanelScrollTracks(editor);
}

/* Sets the sprite at 0x4f14 to animation 0x110 if bit 6 of the byte at
 * 0x4b8d is set. */
void PlayAnimIfFlagSet(u8 *editor) {
    if (((u32)(editor[0x4B8D] << 25) >> 31) == 0) {
        return;
    }
    SetSpriteAnimationIndex(editor + 0x4F14, 0x110);
}
