/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetMusicSettingSpriteFrame107 ov018_021eae58_usa_m2c_callsite_sweep_sp2p4_byte
#define SetMusicSettingSpriteFrame10C ov018_021eaeac_usa_m2c_callsite_sweep_sp2p4_byte
#define SetEntryAnimation target_02011960_a4
#define gMusicEditTrack target_021a2c48
#define gMusicEditPatternIndex target_021a2bac
#define gMusicEditSong target_021a2c50
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

extern s32 gMusicEditPatternIndex;
extern s32 gMusicEditTrack;
extern MusicSong *gMusicEditSong;
void SetEntryAnimation(void *, s32, s32, s32);

/* Start of the edited pattern minus MUSIC_SONG_PATTERNS_OFFSET: the address
 * the retail code computes (and also passes on as SetEntryAnimation's fourth
 * argument). */
#define EDIT_PATTERN_BASE() ((u8 *)gMusicEditSong + gMusicEditPatternIndex * sizeof(MusicPattern))

/* Sets widgets314C[4] to frame `first + 2 * volume`, where volume is the
 * edited track's volume index in the edited pattern. */
void SetMusicSettingSpriteFrame107(NoteEditor *editor, s32 first) {
    u8 *base;

    base = EDIT_PATTERN_BASE();
    SetEntryAnimation(&editor->widgets314C[4], 0,
                      first + (base + gMusicEditTrack)[MUSIC_SONG_PATTERNS_OFFSET + MUSIC_PATTERN_VOLUME_OFFSET] * 2,
                      (s32)base);
}

/* Sets widgets314C[5] to frame `first + 2 * pan`, where pan is the edited
 * track's pan index in the edited pattern. */
void SetMusicSettingSpriteFrame10C(NoteEditor *editor, s32 first) {
    u8 *base;

    base = EDIT_PATTERN_BASE();
    SetEntryAnimation(&editor->widgets314C[5], 0,
                      first + (base + gMusicEditTrack)[MUSIC_SONG_PATTERNS_OFFSET + MUSIC_PATTERN_PAN_OFFSET] * 2,
                      (s32)base);
}
