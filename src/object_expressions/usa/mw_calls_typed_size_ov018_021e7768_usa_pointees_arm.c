/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetMusicSettingAndApply ov018_021e7768_usa_pointees
#define gMusicEditTrack target_021a2c48
#define gMusicEditPatternIndex target_021a2bac
#define gMusicEditSong target_021a2c50
#define SetWidgetTextFromTable target_02037c78_a4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/music.h"

extern s32 gMusicEditPatternIndex;
extern s32 gMusicEditTrack;
extern MusicSong *gMusicEditSong;
void SetWidgetTextFromTable(void *, void *, s32, s32);

/* Stores the instrument in the editor's byte at 0x2b728 as the edited
 * track's instrument in the edited pattern (the drum kit for the rhythm
 * track), then sets `widget`'s text from the table entry for it (0x30 is
 * added for the rhythm track, probably because drum kits follow the 48
 * instruments in the table). */
void SetMusicSettingAndApply(u8 *editor, void *widget) {
    u32 instrument;

    instrument = editor[0x2B728];
    gMusicEditSong->patterns[gMusicEditPatternIndex].instrument[gMusicEditTrack] = instrument;
    if (gMusicEditTrack == 4) {
        instrument += 0x30;
    }
    SetWidgetTextFromTable(editor, widget, (s32)instrument, gMusicEditTrack);
}
