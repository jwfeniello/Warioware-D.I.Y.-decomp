/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplyTrackVolumeToChannel ov018_021ebce4_usa_affine
#define NNS_SndPlayerSetVolume target_0208c368
#define gMusicEditPatternIndex target_021a2bac
#define gMusicEditSong target_021a2c50
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

s32 NNS_SndPlayerSetVolume();
extern u8 target_021fb128[]; /* volume for each volume index */
extern s32 gMusicEditPatternIndex;
extern MusicSong *gMusicEditSong;

/* Applies the edited pattern's volume for `track` to that track's sound
 * handle (trackSounds). */
void ApplyTrackVolumeToChannel(NoteEditor *editor, s32 track) {
    if (track != MUSIC_RHYTHM_TRACK) {
        NNS_SndPlayerSetVolume(&editor->trackSounds[track],
                               target_021fb128[(u8)gMusicEditSong->patterns[gMusicEditPatternIndex].volume[track]]);
        return;
    }
    NNS_SndPlayerSetVolume(&editor->trackSounds[MUSIC_RHYTHM_TRACK], target_021fb128[(u8)gMusicEditSong->patterns[gMusicEditPatternIndex].volume[MUSIC_RHYTHM_TRACK]]);
}
