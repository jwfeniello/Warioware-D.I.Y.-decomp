typedef int s32;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"
#include "wwdiy/decls/main_lib_nitro.h"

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
