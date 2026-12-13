/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleSoundPanelListTouch ov018_021e6d0c_usa_m2c
#define SetAllNoteControlsDirtyFlag ov018_021e7060_usa_m2c
#define GetTouchHistoryEntry target_02005950
#define ClampInt_021de4e0 target_021de4e0
#define gTouchInput target_020c97d8
#define GetTouchYRelative_021e6d90 target_021e6d90
#define _s32_div_f target_020b3f68
#define SelectMusicEditorTrack target_021eb670
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
#include "wwdiy/music_editor.h"

 GetTouchHistoryEntry();
 ClampInt_021de4e0();
extern int gTouchInput; /* touch history (GetTouchHistoryEntry) */
s16 GetTouchYRelative_021e6d90();
s32 _s32_div_f();
/* Declared returning a value (it is void): the handler returns whatever the
 * call leaves in r0. */
u32 SelectMusicEditorTrack();

/* Touch handler of the track list in the sound panel (`area` is probably
 * the list widget): while it is held, turns the touch y into a row (13 px
 * per row, first row at y = -33), subtracts the list shift and selects that
 * track, clamped to the tracks shown. */
u32 HandleSoundPanelListTouch(NoteEditor *editor, MusicWidget *area) {
    s32 track;
    u32 held;
    unsigned char touchId;

    held = area->held;
    if (held != 0) {
        touchId = area->touchId;
        GetTouchHistoryEntry(&gTouchInput, touchId);
        track = _s32_div_f(GetTouchYRelative_021e6d90(area, touchId) + 33, 13) - editor->trackListShift;
        ClampInt_021de4e0(&track, 0, MUSIC_TRACKS - 1 - editor->trackListShift);
        held = SelectMusicEditorTrack(editor, track);
    }
    return held;
}

/* Sets bit 0 of drawFlags of the first 127 note sprites. */
void SetAllNoteControlsDirtyFlag(NoteEditor *editor) {
    MusicWidget *sprite;
    s32 i;
    unsigned char flags;

    i = 0;
    do {
        sprite = &editor->noteSprites[i];
        flags = sprite->drawFlags;
        i += 1;
        sprite->drawFlags = (signed char) ((flags & ~1) | 1);
    } while (i < 4 * MUSIC_STEPS - 1);
}
