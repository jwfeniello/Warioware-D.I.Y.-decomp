typedef unsigned int u32;
typedef int s32;
typedef signed char s8;
#include "wwdiy/music_editor.h"

 RequestSceneMode();
 ReturnToPreviousScene();
 ShowTimedButtonHint();
extern s32 gMusicEditTrack; /* 0-3 melodic, 4 rhythm */
extern s8 target_021a2b75;

/* Animates the prompt text for `widget`, with entry 1 of the table for the
 * rhythm track and entry 0 for a melodic track. */
void OpenPromptWithModeFlag_021e77bc(NoteEditor *editor, MusicWidget *widget) {
    s32 entry;

    if (gMusicEditTrack == MUSIC_RHYTHM_TRACK) {
        entry = 1;
    } else {
        entry = 0;
    }
    ShowTimedButtonHint(editor, widget, entry, 0);
}

/* Calls ReturnToPreviousScene on the scene manager. */
void MarkSoundEditorSceneDirty(NoteEditor *editor) {
    ReturnToPreviousScene(editor->sceneManager);
}

/* Requests scene mode 0x11 from the scene manager and sets target_021a2b75. */
void ChangeSceneAndSetFlag(NoteEditor *editor) {
    RequestSceneMode(editor->sceneManager, 0x11);
    target_021a2b75 = 1;
}
