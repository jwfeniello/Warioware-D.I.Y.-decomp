/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenSongGenerator ov018_021e6054_usa_m2c_consensus_sweep_sp2p4_aggregate
#define IsEditedPatternLocked target_021ec084
#define gNoCallback target_020bfc00
#define gMusicEditPatternIndex target_021a2bac
#define gMusicEditSong target_021a2c50
#define SetControlVisibility target_0200ea20
#define ShowButtonStateAndPlaySound target_02037bd4
#define AnimatePromptTextFromTable target_02037cf8
#define MemCopyAsm target_020956d8
#define HandleNoteEditorStopButton target_021e5240
#define SetSoundEditorPanelFlags_021e6f48 target_021e6f48
#define LoadUpperScoreBackground target_021ea640
#define SetPromptMessageAndShow target_021f8570
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/music_editor.h"
#define NULL 0

extern MusicCallback gNoCallback; /* empty callback */
extern s32 gMusicEditPatternIndex;
extern MusicSong *gMusicEditSong;
extern void *target_021a2c4c;
s32 IsEditedPatternLocked(void);
void SetControlVisibility(void *, s32);
void ShowButtonStateAndPlaySound(void *, void *, u8, s32, s32);
void AnimatePromptTextFromTable(void *, void *, s32, s32);
void MemCopyAsm(void *, u32, u32);
void HandleNoteEditorStopButton(void *, void *);
void SetSoundEditorPanelFlags_021e6f48(void *, s32);
void LoadUpperScoreBackground(void *);
void SetPromptMessageAndShow(void *, void *, s16, s32);

/* Unless the edited pattern is locked (IsEditedPatternLocked): clears
 * callback94, activates the button, hides widgets44D4[3], copies the edited
 * pattern to backups[2] (probably so the settings can be restored), selects
 * the instrument tab when playState is 1 or 2, shows the generator panel's
 * prompt with message 0x120002 ("Allow me to compose a phrase for
 * you!") and sets settingsOpen: this opens the song generator, not the track
 * settings. */
void OpenSongGenerator(NoteEditor *editor, MusicWidget *button) {
    if (IsEditedPatternLocked() != 0) {
        return;
    }
    editor->callback94 = gNoCallback;
    ShowButtonStateAndPlaySound(editor, button, 0U, 1, 0);
    SetSoundEditorPanelFlags_021e6f48(editor, 1);
    SetControlVisibility(&editor->widgets44D4[3], 0);
    MemCopyAsm(&gMusicEditSong->patterns[gMusicEditPatternIndex], (u32)&editor->backups[2], sizeof(MusicPattern));
    if ((u32)(editor->playState - 1) <= 1U) {
        HandleNoteEditorStopButton(editor, &editor->widgets44D4[0]);
    }
    AnimatePromptTextFromTable(editor, button, 0, -1);
    LoadUpperScoreBackground(editor);
    SetPromptMessageAndShow(&editor->generator, &editor->images[0], 0x300, 0x120002);
    editor->settingsOpen = 1;
    if (target_021a2c4c != NULL) {
        *(s16 *)((u8 *)target_021a2c4c + 0x10) = 1;
    }
}
