/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdatePlaybackTimeDigits ov018_021f374c_usa_recovered_operand
#define SetSpriteAnimationIndex target_0200aa2c
#define gMusicSong target_021a2c1c
#define _s32_div_f target_020b3f68
#define ComputeRecordTempoValue target_02031e90_a2
#define ComputeTempoScaledTime target_021f7588_a2525204430
#define GetCurrentSoundSelectionByte target_021f78a0_a2
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef unsigned long long u64;
#include "wwdiy/music.h"
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))

/* _s32_div_f returns the quotient in r0 and the remainder in r1. */
extern u64 target_020b3f68_pair();
extern MusicSong *gMusicSong;
s32  target_020b3f68_a3(s32, s32, s32);
s32 _s32_div_f(s32, s32);
s32 ComputeTempoScaledTime(void *);
u8  ComputeRecordTempoValue(void *, s32);
u8  GetCurrentSoundSelectionByte(void *, s32);
u8 target_02031e90(void *);
u8 target_021f78a0(void *);
void SetSpriteAnimationIndex(void *, s16);

/* Three digit sprites (0x170 bytes apart) of the playback time display. */
#define TIME_MINUTES_SPRITE 0x18874
#define TIME_TENS_SPRITE 0x189E4
#define TIME_SECONDS_SPRITE 0x18B54
#define DIGIT_ANIM_0 0x185     /* animation index of digit 0; 1-9 follow */
#define DIGIT_ANIM_BLANK 0x18F /* shown when there is no time to display */

/* Shows the playback time as m:ss on three digit sprites. Both the playback
 * position (editor +0x1C5F8) and the song length (pattern_count * 0xF0000)
 * are scaled by 120 / BPM, BPM = 60 + 10 * tempo (120 when the tempo byte
 * is 0xFF). The digits are blanked when the song has no patterns or the
 * position has reached the end. The time is clamped to
 * ComputeRecordTempoValue(gMusicSong), probably the song length in seconds. */
void UpdatePlaybackTimeDigits(u8 *editor) {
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

    seconds = ComputeTempoScaledTime(editor);
    tempo = target_021f78a0(editor);
    if (tempo == -1U) {
        bpm = 120;
    } else {
        bpm = (tempo * 10) + 60;
    }
    position = _s32_div_f(M2C_FIELD(editor, s32 *, 0x1C5F8), bpm) * 120;
    tempo_2 = GetCurrentSoundSelectionByte(editor, 120);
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
    if (seconds > (s32) ComputeRecordTempoValue(gMusicSong, song_end)) {
        seconds = (s32) target_02031e90(gMusicSong);
    }
    if (((u8)gMusicSong->pattern_count == 0) || (at_end != 0)) {
        SetSpriteAnimationIndex(editor + TIME_MINUTES_SPRITE, DIGIT_ANIM_BLANK);
        SetSpriteAnimationIndex(editor + TIME_TENS_SPRITE, DIGIT_ANIM_BLANK);
        SetSpriteAnimationIndex(editor + TIME_SECONDS_SPRITE, DIGIT_ANIM_BLANK);
        return;
    }
    SetSpriteAnimationIndex(editor + TIME_MINUTES_SPRITE, (s16) ((s16) _s32_div_f(seconds, 60) + DIGIT_ANIM_0));
    remainder = (s16) SECOND_REG(target_020b3f68_pair(seconds, 60)); /* seconds % 60 */
    SetSpriteAnimationIndex(editor + TIME_TENS_SPRITE, (s16) (_s32_div_f((s32) remainder, 10) + DIGIT_ANIM_0));
    SetSpriteAnimationIndex(editor + TIME_SECONDS_SPRITE, (s16) (SECOND_REG(target_020b3f68_pair((s32) remainder, 10)) + DIGIT_ANIM_0));
}
