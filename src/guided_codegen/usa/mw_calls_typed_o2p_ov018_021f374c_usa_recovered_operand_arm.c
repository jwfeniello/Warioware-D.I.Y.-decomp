/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdatePlaybackTimeDigits ov018_021f374c_usa_recovered_operand
#define SetSpriteAnimationIndex target_0200aa2c
#define gMusicSong target_021a2c1c
#define _s32_div_f target_020b3f68
#define GetSongLengthSeconds target_02031e90_a2
#define GetShownSongTempo target_021f78a0_a2
#define ComputeTempoScaledTime target_021f7588_a2525204430
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef unsigned long long u64;
#include "wwdiy/music_editor.h"
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))

/* _s32_div_f returns the quotient in r0 and the remainder in r1. */
extern u64 target_020b3f68_pair();
extern MusicSong *gMusicSong;
s32  target_020b3f68_a3(s32, s32, s32);
s32 _s32_div_f(s32, s32);
/* GetSongLengthSeconds (02031e90) returns the song length in seconds,
 * pattern_count * 480 / BPM, truncated to a byte. It and
 * GetShownSongTempo (021f78a0, the tempo index) are each
 * declared twice, under two link names, as the matched code calls them;
 * the second argument of the _a2 forms is not used by the callees. */
s32 ComputeTempoScaledTime(ArrangementScene *);
u8  GetSongLengthSeconds(MusicSong *, s32);
u8  GetShownSongTempo(ArrangementScene *, s32);
u8 target_02031e90(MusicSong *);
u8 target_021f78a0(ArrangementScene *);
void SetSpriteAnimationIndex(u8 *, s16);

/* The playback time digits: minutes, tens of seconds, seconds. */
#define TIME_MINUTES_SPRITE timeDigits[0].image
#define TIME_TENS_SPRITE timeDigits[1].image
#define TIME_SECONDS_SPRITE timeDigits[2].image
#define DIGIT_ANIM_0 0x185     /* animation index of digit 0; 1-9 follow */
#define DIGIT_ANIM_BLANK 0x18F /* shown when there is no time to display */

/* Shows the playback time as m:ss on timeDigits[0]-[2]. Both the playback
 * position (timing.position) and the song length (pattern_count * 0xF0000)
 * are scaled by 120 / BPM, BPM = 60 + 10 * tempo (120 when the tempo byte
 * is 0xFF). The digits are blanked when the song has no patterns or the
 * position has reached the end. The time is clamped to
 * GetSongLengthSeconds(gMusicSong), the song length in seconds. */
void UpdatePlaybackTimeDigits(ArrangementScene *scene) {
    s32 seconds;
    s32 song_end;
    s32 position;
    s32 bpm;
    s32 bpm_2;
    s16 remainder;
    s32 at_end;
    u8 tempo;
    u8 tempo_2;
    u8 pattern_count;

    seconds = ComputeTempoScaledTime(scene);
    tempo = target_021f78a0(scene);
    if (tempo == -1U) {
        bpm = 120;
    } else {
        bpm = (tempo * 10) + 60;
    }
    position = _s32_div_f(scene->timing.position, bpm) * 120;
    tempo_2 = GetShownSongTempo(scene, 120);
    pattern_count = (u8)gMusicSong->pattern_count;
    if (tempo_2 == -1U) {
        bpm_2 = 120;
    } else {
        bpm_2 = (tempo_2 * 10) + 60;
    }
    at_end = 0;
    song_end = target_020b3f68_a3(pattern_count * 0xF0000, bpm_2, (s32) pattern_count) * 120;
    if (position >= song_end) {
        at_end = 1;
    }
    if (seconds > (s32) GetSongLengthSeconds(gMusicSong, song_end)) {
        seconds = (s32) target_02031e90(gMusicSong);
    }
    if (((u8)gMusicSong->pattern_count == 0) || (at_end != 0)) {
        SetSpriteAnimationIndex(scene->TIME_MINUTES_SPRITE, DIGIT_ANIM_BLANK);
        SetSpriteAnimationIndex(scene->TIME_TENS_SPRITE, DIGIT_ANIM_BLANK);
        SetSpriteAnimationIndex(scene->TIME_SECONDS_SPRITE, DIGIT_ANIM_BLANK);
        return;
    }
    SetSpriteAnimationIndex(scene->TIME_MINUTES_SPRITE, (s16) ((s16) _s32_div_f(seconds, 60) + DIGIT_ANIM_0));
    remainder = (s16) SECOND_REG(target_020b3f68_pair(seconds, 60)); /* seconds % 60 */
    SetSpriteAnimationIndex(scene->TIME_TENS_SPRITE, (s16) (_s32_div_f((s32) remainder, 10) + DIGIT_ANIM_0));
    SetSpriteAnimationIndex(scene->TIME_SECONDS_SPRITE, (s16) (SECOND_REG(target_020b3f68_pair((s32) remainder, 10)) + DIGIT_ANIM_0));
}
