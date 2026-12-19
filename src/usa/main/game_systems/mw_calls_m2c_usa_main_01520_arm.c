/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopySongPattern main_02031e70_usa_m2c
#define ClearRecord main_02031fa4_usa_m2c
#define ClearComic main_020320d0_usa_m2c
#define ClearComicB main_02032160_usa_m2c
#define InitBlankRecord target_02031ebc
#define MIi_CpuClearFast target_02095568
#define CopyMusicPattern target_02031da4
/* NAMES END */
#include "wwdiy/music.h"

void CopyMusicPattern();                   /* (to, from) */
void InitBlankRecord();
void MIi_CpuClearFast();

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
