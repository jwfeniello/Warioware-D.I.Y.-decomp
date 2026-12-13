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
#define SaveUndoPattern target_021e973c
#define RestoreSongNoteBackup target_021e9918
#define RefreshScoreNoteSprites target_021ea7ec
#define AnimatePromptTextFromTable target_02037cf8
#define MarkNoteEditorEdited target_021e9834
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
#include "wwdiy/music_editor.h"

SetSpriteAnimationIndex();
StartWidgetMotionAnimated();
ActivateButtonAndPlaySound();
AnimatePromptTextFromTable();
StartPanelScrollTracks();
SaveUndoPattern();
MarkNoteEditorEdited();
RestoreSongNoteBackup();
ClearMovedNotes();
PasteSelectedNotes();
RevertPendingScoreEdit();
ShowEditorPromptMessage();
ClearScoreSelection();
RefreshScoreNoteSprites();
target_021eac94();
extern s32 gMusicEditTrack;

/* Button handler: saves the edited pattern to backups[0]
 * (SaveUndoPattern), drops the moved selection into the pattern,
 * redraws the score, resets selectState to 0, animates selection button
 * widgets314C[10], clears bit 0 of motionFlags on [10]-[12] and sets it on
 * [9], clears the selection, resets trackListShift and sets the track's
 * icon (panelWidgets[4]). */
void HandleSoundEditorPasteNotes_021e6724(NoteEditor *editor, MusicWidget *button) {
    ActivateButtonAndPlaySound(editor, button, 0U, 1, 0);
    AnimatePromptTextFromTable(editor, button, 0, 0);
    SaveUndoPattern(editor);
    MarkNoteEditorEdited(editor);
    PasteSelectedNotes(editor);
    ClearMovedNotes(editor);
    RefreshScoreNoteSprites(editor);
    target_021eac94(editor);
    editor->selectState = 0;
    StartWidgetMotionAnimated(&editor->widgets314C[10]);
    editor->widgets314C[10].motionFlags &= ~1;
    editor->widgets314C[11].motionFlags &= ~1;
    editor->widgets314C[12].motionFlags &= ~1;
    editor->widgets314C[9].motionFlags = (u8)((editor->widgets314C[9].motionFlags & ~1) | 1);
    ClearScoreSelection(editor);
    editor->trackListShift = 0;
    StartPanelScrollTracks(editor);
    SetSpriteAnimationIndex(editor->panelWidgets[4].image, (s16)((gMusicEditTrack * 3) + 0x114));
}

/* Button handler: reverts the pending score edit, animates widgets314C[11]
 * and clears bit 0 of its motionFlags. */
/* Older version, not used by the build: the current source of this function is src/typed/usa/mw_calls_typed_ov018_usa_0_1_arm.c. */
void ActivateSoundPanelControl(NoteEditor *editor, MusicWidget *button) {
    ActivateButtonAndPlaySound(editor, button, 0U, 1, 0);
    RevertPendingScoreEdit(editor);
    StartWidgetMotionAnimated(&editor->widgets314C[11]);
    editor->widgets314C[11].motionFlags &= ~1;
    editor->trackListShift = 0;
    StartPanelScrollTracks(editor);
}

/* Button handler: copies the notes of backups[3] back
 * (RestoreSongNoteBackup), shows a prompt, redraws the score, animates
 * widgets314C[12] and clears bit 0 of its motionFlags. */
void ActivateSoundEditorPanel(NoteEditor *editor, MusicWidget *button) {
    ActivateButtonAndPlaySound(editor, button, 0U, 1, 0);
    RestoreSongNoteBackup(editor);
    ShowEditorPromptMessage(editor);
    RefreshScoreNoteSprites(editor);
    target_021eac94(editor);
    StartWidgetMotionAnimated(&editor->widgets314C[12]);
    editor->widgets314C[12].motionFlags &= ~1;
    editor->trackListShift = 0;
    StartPanelScrollTracks(editor);
}

/* Sets the sprite of panelWidgets[2] to animation 0x110 while
 * panelWidgets[0] is held. */
void PlayAnimIfFlagSet(NoteEditor *editor) {
    if (editor->panelWidgets[0].held == 0) {
        return;
    }
    SetSpriteAnimationIndex(editor->panelWidgets[2].image, 0x110);
}
