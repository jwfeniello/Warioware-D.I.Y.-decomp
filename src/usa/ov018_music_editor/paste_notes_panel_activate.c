typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"
#include "wwdiy/decls/main_data.h"

SetSpriteAnimationIndex();
StartWidgetMotionAnimated();
ShowButtonStateAndPlaySound();
ShowTimedButtonHint();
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
RefreshPatternOverview();

/* Button handler: saves the edited pattern to backups[0]
 * (SaveUndoPattern), drops the moved selection into the pattern,
 * redraws the score, resets selectState to 0, animates selection button
 * widgets314C[10], clears bit 0 of motionFlags on [10]-[12] and sets it on
 * [9], clears the selection, resets trackListShift and sets the track's
 * icon (panelWidgets[4]). */
void HandleSoundEditorPasteNotes_021e6724(NoteEditor *editor, MusicWidget *button) {
    ShowButtonStateAndPlaySound(editor, button, 0U, 1, 0);
    ShowTimedButtonHint(editor, button, 0, 0);
    SaveUndoPattern(editor);
    MarkNoteEditorEdited(editor);
    PasteSelectedNotes(editor);
    ClearMovedNotes(editor);
    RefreshScoreNoteSprites(editor);
    RefreshPatternOverview(editor);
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
/* Older version, not used by the build: the current source of this function is src/usa/ov018_music_editor/sound_editor_mode_toggle.c. */
void ActivateSoundPanelControl(NoteEditor *editor, MusicWidget *button) {
    ShowButtonStateAndPlaySound(editor, button, 0U, 1, 0);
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
    ShowButtonStateAndPlaySound(editor, button, 0U, 1, 0);
    RestoreSongNoteBackup(editor);
    ShowEditorPromptMessage(editor);
    RefreshScoreNoteSprites(editor);
    RefreshPatternOverview(editor);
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
