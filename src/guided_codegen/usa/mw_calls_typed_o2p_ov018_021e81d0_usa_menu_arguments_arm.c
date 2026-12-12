/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleScoreTouchRelease ov018_021e81d0_usa_menu_arguments
#define gMusicEditTrack target_021a2c48
#define SetWidgetPositionY target_0200f610
#define _s32_div_f target_020b3f68
#define StopSoundHandle_02005be0 target_02005be0
#define SetControlVisibility target_0200ea20
#define MarkNoteEditorEdited target_021e9834
#define CopySceneTrackRowToSave target_021e98dc
#define IsEditedPatternLocked target_021ec084
#define PlaySoundEffect target_02005ba4
#define SetSpriteAnimationIndex target_0200aa2c
#define StartPanelScrollTracks target_021e01e4
#define CopySelectedNotes target_021e9c48
#define RefreshScoreNoteSprites target_021ea7ec
#define UpdateScoreBlendStep target_021eb4fc
#define RemoveDuplicateDrumNotes target_021eb550
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

extern s32 gMusicEditTrack;
s32 _s32_div_f(s32, s32);
s32 IsEditedPatternLocked(NoteEditor *);
void PlaySoundEffect(MusicSound *, s32);
void StopSoundHandle_02005be0(MusicSound *, s32);
void SetSpriteAnimationIndex(void *, short);
void SetControlVisibility(MusicWidget *, s32);
void SetWidgetPositionY(MusicWidget *, s32);
void StartPanelScrollTracks(NoteEditor *);
void MarkNoteEditorEdited(NoteEditor *);
void CopySceneTrackRowToSave(NoteEditor *);
void CopySelectedNotes(NoteEditor *);
void RefreshScoreNoteSprites(NoteEditor *);
void target_021eac94(NoteEditor *);
void UpdateScoreBlendStep(NoteEditor *);
void RemoveDuplicateDrumNotes(NoteEditor *, s32);

/* Handles the end of a touch on the note grid. A note or drum that was being
 * drawn is finished (for the rhythm track every step's drum rows are packed
 * again), and an erase stroke that changed the pattern plays the edit sound.
 * Then, if a new selection was made (NOTE_SELECT_STRETCHING), the edited
 * pattern is saved (CopySceneTrackRowToSave), the selected notes are copied,
 * the track list is shifted by one row and, while moveX and moveY are 0,
 * the selection panel buttons widgets314C[10]-[12] are placed at y = 32
 * with [10] and [12] enabled; the selection's track and step range are
 * stored. After that or after a move (NOTE_SELECT_MOVING) the
 * move offset is applied to the rectangle and the state becomes
 * NOTE_SELECT_SELECTED. */
void HandleScoreTouchRelease(NoteEditor *editor) {
    s32 sound;
    s32 step;
    MusicWidget *sprite;
    u32 state;

    if (IsEditedPatternLocked(editor) != 0) {
        return;
    }
    if (editor->panelWidgets[0].held) {
        return;
    }
    editor->gridTouched = 0;
    sprite = editor->drawSprite;
    if (sprite != 0) {
        SetControlVisibility(sprite, 1);
    }
    if (editor->drawStep != -1) {
        MarkNoteEditorEdited(editor);
        if (gMusicEditTrack == MUSIC_RHYTHM_TRACK) {
            step = 0;
            do {
                RemoveDuplicateDrumNotes(editor, step);
                step += 1;
            } while (step < MUSIC_STEPS);
            RefreshScoreNoteSprites(editor);
        }
        target_021eac94(editor);
        editor->drawStep = -1;
    }
    if (editor->eraseBackedUp != 0) {
        MarkNoteEditorEdited(editor);
        editor->eraseBackedUp = 0;
    }
    UpdateScoreBlendStep(editor);
    editor->drawSprite = 0;
    SetControlVisibility(&editor->noteLabel, 0);
    StopSoundHandle_02005be0(&editor->sound23484, 0);
    state = editor->selectState;
    switch (state) {
    case NOTE_SELECT_STRETCHING:
        CopySceneTrackRowToSave(editor);
        CopySelectedNotes(editor);
        editor->trackListShift = 1;
        StartPanelScrollTracks(editor);
        if (gMusicEditTrack == MUSIC_RHYTHM_TRACK) {
            SetSpriteAnimationIndex(editor->panelWidgets[4].image, (short)((gMusicEditTrack * 3) + 0x116));
        }
        if ((editor->moveX == 0) && (editor->moveY == 0)) {
            SetWidgetPositionY(&editor->widgets314C[10], 0x20);
            SetWidgetPositionY(&editor->widgets314C[11], 0x20);
            SetWidgetPositionY(&editor->widgets314C[12], 0x20);
            editor->widgets314C[10].motionFlags = (editor->widgets314C[10].motionFlags & ~1) | 1;
            editor->widgets314C[12].motionFlags = (editor->widgets314C[12].motionFlags & ~1) | 1;
            editor->widgets314C[11].motionFlags &= ~1;
        }
        editor->selectTrack = gMusicEditTrack;
        editor->selectFirstStep = editor->firstVisibleStep + _s32_div_f(editor->selectLeft, NOTE_EDITOR_STEP_WIDTH);
        editor->selectEndStep = editor->firstVisibleStep + _s32_div_f(editor->selectRight, NOTE_EDITOR_STEP_WIDTH);
        /* fall through */
    case NOTE_SELECT_MOVING:
        editor->selectState = NOTE_SELECT_SELECTED;
        editor->selectLeft += editor->moveX;
        editor->selectRight += editor->moveX;
        editor->selectTop += editor->moveY;
        editor->selectBottom += editor->moveY;
        editor->moveX = 0;
        editor->moveY = 0;
        StopSoundHandle_02005be0(&editor->sound23484, 0);
        /* selectState was just set to NOTE_SELECT_SELECTED, so this plays
         * sound 0x30. */
        if (editor->selectState == NOTE_SELECT_MOVING) {
            sound = 0x33;
        } else {
            sound = 0x30;
        }
        PlaySoundEffect(&editor->soundEffects, sound);
        return;
    }
}
