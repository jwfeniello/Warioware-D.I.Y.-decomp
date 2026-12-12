/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetMusicSettingAndApply ov018_021e7768_usa_pointees
#define gMusicEditTrack target_021a2c48
#define SetWidgetTextFromTable target_02037c78_a4
#define gMusicEditPatternIndex target_021a2bac
#define gMusicEditSong target_021a2c50
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

extern s32 gMusicEditPatternIndex;
extern s32 gMusicEditTrack;
extern MusicSong *gMusicEditSong;
void SetWidgetTextFromTable(NoteEditor *, MusicWidget *, s32, s32);

/* Stores the instrument chosen in the picker (picker.instrument) as the
 * edited track's instrument in the edited pattern (the drum kit for the
 * rhythm track), then sets `widget`'s text from the table entry for it.
 * 48 is added for the rhythm track, probably because the kits follow the
 * 48 instruments in the table, as in the picker's icon sheet. */
void SetMusicSettingAndApply(NoteEditor *editor, MusicWidget *widget) {
    u32 instrument;

    instrument = editor->picker.instrument;
    gMusicEditSong->patterns[gMusicEditPatternIndex].instrument[gMusicEditTrack] = instrument;
    if (gMusicEditTrack == MUSIC_RHYTHM_TRACK) {
        instrument += MUSIC_INSTRUMENTS;
    }
    /* Called with four arguments (SetWidgetTextFromTable): r3 holds the track. */
    SetWidgetTextFromTable(editor, widget, (s32)instrument, gMusicEditTrack);
}
