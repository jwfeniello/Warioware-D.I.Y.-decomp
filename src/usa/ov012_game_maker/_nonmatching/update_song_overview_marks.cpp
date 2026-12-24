typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"
#include "wwdiy/music.h"
#include "wwdiy/save_access.h"

/* The phrase's notes and drums in groups of four steps (MusicPattern). */
#define STEP_GROUPS 8
#define GROUP_STEPS 4
struct GamePhraseView {
    u8 pad0[MAKER_GAME_PATTERN];
    MusicPattern pattern;
};

extern "C" {
/* The first of the 16 mark animations of each melodic track: 289, 305,
 * 321, 337. */
extern const short gSongOverviewMarkAnimations[];
void SetSpriteAnimationIndex(u8 *image, short animation);
}
/* songWidgets: the marks of a melodic track's eight groups, then those of
 * the rhythm. */
#define SONG_TRACK_MARK(track, group) ((group) + ((track) * STEP_GROUPS + 4))
#define SONG_DRUM_MARK 36
/* Mark animations 353-368 show the rhythm. */
#define DRUM_MARK_ANIMATION 353
#pragma always_inline on
static inline void SetAnimation(MakerWidget *widget, short animation) { SetSpriteAnimationIndex(widget->image, animation); }

/* Shows which steps of the song have notes: each of the five tracks has
 * eight marks, one per four steps, and a mark's animation number is the
 * track's first one plus a bit per step (bit 0 the first step). The four
 * drum rows count as one track. */
extern "C" void UpdateSongOverviewMarks(MicrogameMaker *scene) {
    for (int group = 0; group < STEP_GROUPS; group++) {
        for (int track = 0; track < MUSIC_MELODIC_TRACKS; track++) {
            int steps = 0;
            const signed char *cell = (const signed char *)((GamePhraseView *)gSaveManager.writeRecord) + (track * MUSIC_STEPS + group * GROUP_STEPS);
            for (int step = GROUP_STEPS - 1; step >= 0; step--) {
                steps <<= 1;
                if (cell[step + MAKER_GAME_PATTERN] != MUSIC_NO_NOTE)
                    steps |= 1;
            }
            SetAnimation(&scene->songWidgets[SONG_TRACK_MARK(track, group)], steps + gSongOverviewMarkAnimations[track]);
        }
        int steps = 0;
        const signed char *notes = (const signed char *)((GamePhraseView *)gSaveManager.writeRecord);
        for (int step = GROUP_STEPS - 1; step >= 0; step--) {
            int cell = step + group * GROUP_STEPS;
            steps <<= 1;
            int row;
            for (row = 0; row < MUSIC_DRUM_ROWS; row++)
                if ((notes + cell)[row * MUSIC_STEPS + MAKER_GAME_PATTERN + MUSIC_PATTERN_DRUMS_OFFSET] != MUSIC_NO_NOTE)
                    break;
            if (row != MUSIC_DRUM_ROWS)
                steps |= 1;
        }
        SetAnimation(&scene->songWidgets[group + SONG_DRUM_MARK], steps + DRUM_MARK_ANIMATION);
    }
}
