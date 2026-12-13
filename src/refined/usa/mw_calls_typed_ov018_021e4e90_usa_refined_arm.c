/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleSoundEditorPasteAction_021e4e90 ov018_021e4e90_usa_refined
#define gScreens target_020c94f4
#define GetDisplayChild target_0201168c
#define PlaySoundEffect target_02005ba4
#define SetPromptTextFromTable target_02037cb4
#define ResetEditorIdleTimer target_02039d3c
#define PasteSelectedNotes target_021e9dac
#define DrawScoreGridTiles target_021ea40c
#define RefreshScoreNoteSprites target_021ea7ec
#define UpdateNoteSelectionHighlight_021eaf3c target_021eaf3c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

extern u8 gScreens[];
void * GetDisplayChild(MusicButtonGroup *, u32);
void PlaySoundEffect(void *, s32);
void SetPromptTextFromTable(NoteEditor *, void *, s32);
void ResetEditorIdleTimer(NoteEditor *);
void PasteSelectedNotes(NoteEditor *);
void DrawScoreGridTiles(NoteEditor *);
void RefreshScoreNoteSprites(NoteEditor *);
void target_021eac94(void *);
void UpdateNoteSelectionHighlight_021eaf3c(NoteEditor *);

/* Pastes the selection: shows the prompt text of the chosen group2CA4
 * button, plays sound effect 5, pastes the notes and redraws the score.
 * widgets314C[10] (bit 0 of motionFlags) is enabled while a selection
 * exists (selectState not 0 or 4) and widgets314C[11] is not;
 * widgets314C[8] is enabled. Makes the int at gScreens + 0x254
 * non-negative and resets the idle timer. */
void HandleSoundEditorPasteAction_021e4e90(NoteEditor *editor) {
    s32 enable;
    s32 hasSelection;
    u32 state;

    SetPromptTextFromTable(editor, GetDisplayChild(&editor->group2CA4, (u32) editor->group2CA4.selected), 0);
    PlaySoundEffect(&editor->soundEffects, 5);
    PasteSelectedNotes(editor);
    RefreshScoreNoteSprites(editor);
    target_021eac94(editor);
    UpdateNoteSelectionHighlight_021eaf3c(editor);
    DrawScoreGridTiles(editor);
    enable = 0;
    hasSelection = 0;
    state = editor->selectState;
    if ((state != 0) && (state != NOTE_SELECT_CLEARED)) {
        hasSelection = 1;
    }
    /* Bit 0 isolated with two shifts; `& 1` compiles differently. */
    if ((hasSelection != 0) && (((u32) (editor->widgets314C[11].motionFlags << 0x1F) >> 0x1F) == 0)) {
        enable = 1;
    }
    editor->widgets314C[10].motionFlags = (editor->widgets314C[10].motionFlags & ~1) | (enable & 1);
    editor->widgets314C[8].motionFlags = (editor->widgets314C[8].motionFlags & ~1) | 1;
    if (*(s32 *)(gScreens + 0x254) < 0) {
        *(s32 *)(gScreens + 0x254) = (s32) (0 - *(s32 *)(gScreens + 0x254));
    }
    ResetEditorIdleTimer(editor);
}
