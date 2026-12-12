/* Songs as stored in a record and edited by the music editor (ov018).
 * Layout: docs/diy_music_format.md. */
#ifndef WWDIY_MUSIC_H
#define WWDIY_MUSIC_H

#define MUSIC_STEPS 32          /* 16th-note steps in a pattern (8 beats) */
#define MUSIC_MELODIC_TRACKS 4
#define MUSIC_DRUM_ROWS 4       /* simultaneous rhythm hits per step */
#define MUSIC_TRACKS 5          /* 4 melodic tracks + rhythm */
#define MUSIC_PATTERNS 24       /* patterns in a record's song */
#define MUSIC_NO_NOTE (-1)

/* Field offsets, for code that addresses song bytes directly. */
#define MUSIC_SONG_PATTERNS_OFFSET 0x7   /* offsetof(MusicSong, patterns) */
#define MUSIC_PATTERN_DRUMS_OFFSET 0x80  /* offsetof(MusicPattern, drums) */
#define MUSIC_PATTERN_VOLUME_OFFSET 0x100
#define MUSIC_PATTERN_PAN_OFFSET 0x105
#define MUSIC_PATTERN_INSTRUMENT_OFFSET 0x10A
#define MUSIC_PATTERN_KIT_OFFSET 0x10E

typedef struct MusicPattern {
    /* 0x000 Note slot 0-24 per step, or MUSIC_NO_NOTE. */
    signed char notes[MUSIC_MELODIC_TRACKS][MUSIC_STEPS];
    /* 0x080 Drum ids 0-13 per step, packed into the lowest rows, or MUSIC_NO_NOTE. */
    signed char drums[MUSIC_DRUM_ROWS][MUSIC_STEPS];
    /* 0x100 Volume index 0-4 per track (0, 32, 64, 96, 127). */
    signed char volume[MUSIC_TRACKS];
    /* 0x105 Pan index 0-4 per track (-64, -32, 0, +32, +64). */
    signed char pan[MUSIC_TRACKS];
    /* 0x10A Instrument 0-47 per melodic track. */
    signed char instrument[MUSIC_MELODIC_TRACKS];
    /* 0x10E Drum kit 0-7. */
    signed char drum_kit;
    /* 0x10F Usually 0; [1] is 1 in a blank pattern (InitTrackEntries). */
    signed char extra[5];
} MusicPattern; /* 0x114 bytes */

typedef struct MusicSong {
    signed char option;        /* 0x0 ToggleSongOptionButton */
    signed char tempo;         /* 0x1 BPM = 60 + 10 * tempo */
    signed char pattern_count; /* 0x2 patterns played, 1-24 */
    signed char reserved[3];   /* 0x3 */
    signed char pattern_slots; /* 0x6 always 24 */
    MusicPattern patterns[MUSIC_PATTERNS]; /* 0x7 */
} MusicSong;

#endif
