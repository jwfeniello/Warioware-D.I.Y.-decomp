#include "wwdiy/music.h"
#include "wwdiy/decls/main_lib_nitro.h"

void CopyMusicPattern();                   /* (to, from) */
void InitBlankRecord();

#define COMIC_SIZE 0x3800                  /* GetCreationSize(SAVE_KIND_COMIC) */
#define SONG_PATTERN(song, i) (&((MusicSong *)(song))->patterns[i])

/* Copies pattern `from` of `source` to pattern `to` of `dest`. */
void CopySongPattern(MusicSong *dest, MusicSong *source, int from, int to) {
    CopyMusicPattern(&dest->patterns[to], &source->patterns[from]);
}

/* Makes the record in the buffer a blank one (InitBlankRecord); the buffer
 * passes through in its register. */
void ClearRecord(void) {
    InitBlankRecord();
}

/* Clear a comic, header included. Two copies of the same function. */
void ClearComic(void *comic) {
    MIi_CpuClearFast(0, comic, COMIC_SIZE);
}

/* The second copy. */
void ClearComicB(void *comic) {
    MIi_CpuClearFast(0, comic, COMIC_SIZE);
}
