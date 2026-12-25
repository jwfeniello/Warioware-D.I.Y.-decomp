typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"
#include "wwdiy/music_access.h"
#include "wwdiy/save_access.h"

/* The phrase's notes and drums in groups of four steps. */
#define STEP_GROUPS 8
#define GROUP_STEPS 4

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
static inline void SetAnimation(MakerWidget *widget, short animation) { SetSpriteAnimationIndex(widget->image, animation); }

/* The edited game, with its one music pattern. */
struct GameMusic {
    u8 pad0[MAKER_GAME_PATTERN];
    PatternAccess pattern;
    const PatternAccess &Pattern() const { return pattern; }
};
static inline GameMusic *EditedGame() { return (GameMusic *)gSaveManager.writeRecord; }

/* Shows which steps of the song have notes: each of the five tracks has
 * eight marks, one per four steps, and a mark's animation number is the
 * track's first one plus a bit per step (bit 0 the first step). The four
 * drum rows count as one track. */
extern "C" void UpdateSongOverviewMarks(MicrogameMaker *scene) {
    for (int group = 0; group < STEP_GROUPS; group++) {
        for (int track = 0; track < MUSIC_MELODIC_TRACKS; track++) {
            int steps = 0;
            for (int i = GROUP_STEPS - 1; i >= 0; i--) {
                steps <<= 1;
                if (EditedGame()->Pattern().Note(track, group * GROUP_STEPS + i) != MUSIC_NO_NOTE)
                    steps |= 1;
            }
            SetAnimation(&scene->songWidgets[SONG_TRACK_MARK(track, group)], steps + gSongOverviewMarkAnimations[track]);
        }
        int steps = 0;
        for (int i = GROUP_STEPS - 1; i >= 0; i--) {
            steps <<= 1;
            int step = group * GROUP_STEPS + i;
            int row;
            for (row = 0; row < MUSIC_DRUM_ROWS; row++)
                if (EditedGame()->Pattern().Drum(row, step) != MUSIC_NO_NOTE)
                    break;
            if (row != MUSIC_DRUM_ROWS)
                steps |= 1;
        }
        SetAnimation(&scene->songWidgets[group + SONG_DRUM_MARK], steps + DRUM_MARK_ANIMATION);
    }
}
