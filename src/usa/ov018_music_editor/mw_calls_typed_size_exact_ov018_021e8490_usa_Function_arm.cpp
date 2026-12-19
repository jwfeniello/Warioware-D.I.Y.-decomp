/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EraseScoreNoteAtTouch ov018_021e8490_usa_Function
#define ClampInt_021de4e0 target_021de4e0
#define gMusicEditSong target_021a2c50
#define _s32_div_f target_020b3f68
#define SaveUndoPattern target_021e973c
#define gMusicEditTrack target_021a2c48
#define gMusicEditPatternIndex target_021a2bac
#define GetTouchHistoryEntry target_02005950
#define PlaySoundEffect target_02005ba4
#define DragScoreNoteOrSelection target_021e8754
#define IsEditedPatternLocked target_021ec084
#define GetTouchYRelative_021e6d90 target_021e6d90
#define PlaySoundOnce target_02005bbc
#define RemoveDuplicateDrumNotes target_021eb550
#define RefreshScoreNoteSprites target_021ea7ec
#define RefreshPatternOverview target_021eac94
#define gTouchInput target_020c97d8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/music_editor.h"

extern "C" s32 IsEditedPatternLocked(NoteEditor *);
extern "C" u16 *GetTouchHistoryEntry(void *, s32);
extern "C" s32 GetTouchYRelative_021e6d90(MusicWidget *, s32);
extern "C" void PlaySoundOnce(MusicSound *, s32);
extern "C" void PlaySoundEffect(MusicSound *, s32);
extern "C" s32 _s32_div_f(s32, s32);
extern "C" void ClampInt_021de4e0(s32 *, s32, s32);
extern "C" void SaveUndoPattern(NoteEditor *);
extern "C" void RemoveDuplicateDrumNotes(NoteEditor *, s32);
extern "C" void RefreshScoreNoteSprites(NoteEditor *);
extern "C" void RefreshPatternOverview(NoteEditor *);
extern "C" void DragScoreNoteOrSelection(NoteEditor *, MusicWidget *);
extern "C" u8 gTouchInput[]; /* touch state passed to GetTouchHistoryEntry */
extern "C" s32 gMusicEditTrack;
/* gMusicEditSong seen as an array of pattern-sized records that start at the
 * song itself: record n holds the notes and drums of patterns[n] after the
 * 7-byte song header. Declaring the global with this type instead of
 * MusicSong * is needed to match. */
struct SongPatternView {
  u8 songHeader[MUSIC_SONG_PATTERNS_OFFSET];
  s8 notes[MUSIC_MELODIC_TRACKS][MUSIC_STEPS];
  s8 drums[MUSIC_DRUM_ROWS][MUSIC_STEPS];
  u8 rest[sizeof(MusicPattern) - MUSIC_SONG_PATTERNS_OFFSET - MUSIC_PATTERN_VOLUME_OFFSET];
};
extern "C" SongPatternView *gMusicEditSong;
extern "C" s32 gMusicEditPatternIndex;
#pragma always_inline on
/* Drum row `row` of the pattern being edited. */
inline s8 *EditDrumRow(SongPatternView *song, s32 row) { return song[gMusicEditPatternIndex].drums[row]; }

#define GRID_HALF_WIDTH 0x60 /* the touch x is relative to the grid's centre */
#define NOTE_ROW_HEIGHT 6    /* pixels per note slot */
#define DRUM_ROW_HEIGHT 11   /* pixels per drum */
#define SOUND_ERASE 0x57

/* Erase tool on the note grid, while the stylus moves: finds the step under
 * the touch (12-pixel columns from firstVisibleStep) and removes the note
 * there if it is the touched slot (6 pixels per slot), or every hit of the
 * touched drum (11 pixels per drum), then packs the drum rows. The pattern
 * is backed up (SaveUndoPattern) before the first change of the
 * stroke (eraseBackedUp). Then passes the touch on to DragScoreNoteOrSelection. */
extern "C" void EraseScoreNoteAtTouch(NoteEditor *editor, MusicWidget *grid)
{
    /* The four values share one stack array, as in the retail code. */
    s32 t[4];
#define drumAt t[0]
#define slotAt t[1]
#define column t[2]
#define step t[3]
    s32 touchId, touchX, touchY;
    s32 hit, slot;

    if (IsEditedPatternLocked(editor) != 0)
        return;
    if (editor->panelWidgets[0].held)
        return;
    touchId = grid->touchId;
    touchX = grid->touchLeft;
    touchX = (s16)(*GetTouchHistoryEntry(gTouchInput, touchId) - touchX);
    touchY = GetTouchYRelative_021e6d90(grid, touchId);
    if (editor->toolGroup.selected == NOTE_TOOL_ERASE) {
        PlaySoundOnce(&editor->sound23484, 0x56);
        column = _s32_div_f(touchX + GRID_HALF_WIDTH, NOTE_EDITOR_STEP_WIDTH);
        ClampInt_021de4e0(&column, 0, NOTE_EDITOR_VISIBLE_STEPS - 1);
        step = editor->firstVisibleStep + column;
        ClampInt_021de4e0(&step, 0, MUSIC_STEPS - 1);
        hit = 0;
        if (gMusicEditTrack != MUSIC_RHYTHM_TRACK) {
            slotAt = _s32_div_f(0x4a - touchY, NOTE_ROW_HEIGHT);
            ClampInt_021de4e0(&slotAt, 0, MUSIC_NOTE_SLOTS - 1);
            slot = slotAt;
            ClampInt_021de4e0(&step, 0, MUSIC_STEPS - 1);
            if (slot == gMusicEditSong[gMusicEditPatternIndex].notes[gMusicEditTrack][step]) {
                PlaySoundEffect(&editor->soundEffects, SOUND_ERASE);
                if (editor->eraseBackedUp == 0) {
                    SaveUndoPattern(editor);
                    editor->eraseBackedUp = 1;
                }
                gMusicEditSong[gMusicEditPatternIndex].notes[gMusicEditTrack][step] = MUSIC_NO_NOTE;
            }
        } else {
            drumAt = _s32_div_f(0x4e - touchY, DRUM_ROW_HEIGHT);
            ClampInt_021de4e0(&drumAt, 0, MUSIC_DRUM_IDS - 1);
            s32 drum = drumAt;
            for (int i = 0; i < MUSIC_DRUM_ROWS; i++) {
                if (drum != MUSIC_NO_NOTE && drum == EditDrumRow(gMusicEditSong, i)[step]) {
                    if (editor->eraseBackedUp == 0) {
                        SaveUndoPattern(editor);
                        editor->eraseBackedUp = 1;
                    }
                    EditDrumRow(gMusicEditSong, i)[step] = MUSIC_NO_NOTE;
                    hit = 1;
                }
            }
            if (hit) {
                PlaySoundEffect(&editor->soundEffects, SOUND_ERASE);
                RemoveDuplicateDrumNotes(editor, step);
            }
        }
        RefreshScoreNoteSprites(editor);
        RefreshPatternOverview(editor);
    }
    DragScoreNoteOrSelection(editor, grid);
}
