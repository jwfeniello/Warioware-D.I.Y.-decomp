/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSongOverviewMarks ov012_021e914c_usa_DrawSongStepMasks_v0
#define SetSpriteAnimationIndex target_0200aa2c
#define gSaveManagerHigh target_021cad24
#define gSongOverviewMarkAnimations target_021ea19c
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"
#include "wwdiy/music.h"

/* The phrase's notes and drums in groups of four steps (MusicPattern). */
#define STEP_GROUPS 8
#define GROUP_STEPS 4
struct GamePhraseView {
    u8 pad0[MAKER_GAME_PATTERN];
    signed char notes[MUSIC_MELODIC_TRACKS][STEP_GROUPS][GROUP_STEPS],
        drums[MUSIC_DRUM_ROWS][STEP_GROUPS][GROUP_STEPS];
};

extern "C" {
extern u8 gSaveManagerHigh[];
/* The first of the 16 mark animations of each melodic track: 289, 305,
 * 321, 337. */
extern short gSongOverviewMarkAnimations[];
void SetSpriteAnimationIndex(u8 *image, short animation);
}

/* The game edited, loaded anew for every test as the retail code does. */
#define PHRASE (*((GamePhraseView **)(gSaveManagerHigh + MAKER_GAME_OFFSET)))

/* MicrogameMaker.songWidgets, from the scene as bytes: with a typed scene
 * the compiler keeps the array's address in a register across the loop. */
#define SONG_WIDGETS_OFFSET 0x1152C
MAKER_FIELD(MicrogameMaker, songWidgets, SONG_WIDGETS_OFFSET);
#define SONG_WIDGETS(scene) ((MakerWidget *)(scene + SONG_WIDGETS_OFFSET))

/* songWidgets: the marks of a melodic track's eight groups, then those of
 * the rhythm. */
#define SONG_TRACK_MARK(track, group) ((group) + ((track) * STEP_GROUPS + 4))
#define SONG_DRUM_MARK 36
/* Mark animations 353-368 show the rhythm. */
#define DRUM_MARK_ANIMATION 353

/* Shows which steps of the song have notes: each of the five tracks has
 * eight marks, one per four steps, and a mark's animation number is the
 * track's first one plus a bit per step (bit 0 the first step). The four
 * drum rows count as one track. */
extern "C" void UpdateSongOverviewMarks(u8 *scene) {
    int group;
    int track;
    for (group = 0; group < STEP_GROUPS; group++) {
        for (track = 0; track < MUSIC_MELODIC_TRACKS; track++) {
            int steps = 0;
            for (int step = GROUP_STEPS - 1; step >= 0; step--) {
                steps <<= 1;
                if (PHRASE->notes[track][group][step] != MUSIC_NO_NOTE)
                    steps |= 1;
            }
            SetSpriteAnimationIndex(SONG_WIDGETS(scene)[SONG_TRACK_MARK(track, group)].image,
                                    steps + gSongOverviewMarkAnimations[track]);
        }
        int steps = 0;
        for (int step = GROUP_STEPS - 1; step >= 0; step--) {
            int row = 0;
            steps <<= 1;
            for (; row < MUSIC_DRUM_ROWS; row++)
                if (PHRASE->drums[row][group][step] != MUSIC_NO_NOTE)
                    break;
            if (row != MUSIC_DRUM_ROWS)
                steps |= 1;
        }
        SetSpriteAnimationIndex(SONG_WIDGETS(scene)[group + SONG_DRUM_MARK].image,
                                steps + DRUM_MARK_ANIMATION);
    }
}
