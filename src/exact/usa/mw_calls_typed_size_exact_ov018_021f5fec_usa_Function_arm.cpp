/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitScorePlaybackView ov018_021f5fec_usa_Function
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
#define IsArrangementMode5 target_021f7928
#define InitTempoTiming target_020346e8
#define GetCurrentSoundSelectionValue target_021f78e4
#define GetCurrentSoundSelectionByte target_021f78a0
#define UpdatePlaybackTimeDigits target_021f374c
#define GetArrangementBarX target_021f44b0
#define BuildSoundPatternBeatMasks target_021f6f18
#define DoNothing_021f5ba0 target_021f5ba0
#define gMusicSong target_021a2c1c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/music.h"

#define F8(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define FS16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define F32(p, o) (*(s32 *)((u8 *)(p) + (o)))

extern "C" s32 IsArrangementMode5(void *);
extern "C" void InitTempoTiming(void *, s32);
extern "C" s32 GetCurrentSoundSelectionValue(void *);
extern "C" s32 GetCurrentSoundSelectionByte(void *);
extern "C" void UpdatePlaybackTimeDigits(void *);
extern "C" s32 GetArrangementBarX(void *, s32);
extern "C" void BuildSoundPatternBeatMasks(void *);
extern "C" void SetSpriteAnimationIndex(void *, s32);
extern "C" void SetControlVisibility(void *, s32);
extern "C" void DoNothing_021f5ba0(void *, s32);

extern "C" u8 target_020c94f4[];
extern "C" u8 target_021fef9c[];
extern "C" MusicSong *gMusicSong;
extern "C" u8 target_021a2b75;
extern "C" s32 target_021a2c0c;

/* Resets the arrangement screen's playback view: mode (5 or 0) at 0x1C5CC,
 * tempo timing, BPM at 0x1C5EC, play position (0x1C600) = song length
 * (0x1C5F8), scroll state, then rebuilds the per-beat step masks (0x1C620)
 * and shows the note marks of the first 11 beats of the 5 tracks
 * (0x170-byte widgets at 0x13204, track * 11 + beat), and positions the
 * other playback widgets (one is placed at pattern_count * 192 + 32). */
extern "C" void InitScorePlaybackView(u8 *editor)
{
    s32 tempo, beat, track, bits, idx;
    u8 *mark;

    if (IsArrangementMode5(editor) != 0) F32(editor, 0x1c5cc) = 5; else F32(editor, 0x1c5cc) = 0;
    InitTempoTiming(editor + 0x1c5e4, 0);
    F32(editor, 0x1c5e8) = GetCurrentSoundSelectionValue(editor);
    tempo = GetCurrentSoundSelectionByte(editor);
    /* BPM from the tempo index (60 + 10 * tempo), 120 if there is none */
    F32(editor, 0x1c5ec) = tempo == -1 ? 0x78 : tempo * 10 + 0x3c;
    F32(editor, 0x1c600) = F32(editor, 0x1c5f8);
    UpdatePlaybackTimeDigits(editor);
    F32(editor, 0x20a4c) = 0;
    F32(editor, 0x20a50) = 0;
    F32(editor, 0x20a54) = 0;
    F32(editor, 0x20a58) = 1;
    F32(editor, 0x20a5c) = 2;
    F32(editor, 0x20a60) = 0x20;
    F32(target_020c94f4, 0x1f4) = -0x20;
    FS16(editor, 0x13140) = 0;
    FS16(editor, 0x12e60) = 9;
    FS16(editor, 0x12e62) = GetArrangementBarX(editor, 0);
    BuildSoundPatternBeatMasks(editor);
    for (beat = 0; beat < 0xb; beat++) {
        for (track = 0; track < 5; track++) {
            idx = track * 0xb + beat;
            bits = F8(editor + beat + track * 0xc0, 0x1c620); /* step bits of this beat */
            if (bits != 0) {
                mark = editor + 0x13204 + idx * 0x170;
                SetSpriteAnimationIndex(mark + 0xc8, (s16)(bits + FS16(target_021fef9c, track * 2)));
                SetControlVisibility(mark, 1);
            } else {
                SetControlVisibility(editor + 0x13204 + idx * 0x170, 0);
            }
            FS16(editor + idx * 0x170, 0x13218) = beat * 0x18 + (F32(editor, 0x1c9e0) >> 12);
            FS16(editor + idx * 0x170, 0x1321a) = track * 0x14 + 0x46;
        }
    }
    FS16(editor, 0xd748) = (u8)gMusicSong->pattern_count * 0xc0 + 0x20;
    FS16(editor, 0xda28) = 0x20;
    FS16(editor, 0xda2a) = 0x33;
    F8(editor, 0xdaf2) = 2;
    FS16(editor, 0xdb98) = 0x20;
    FS16(editor, 0xdb9a) = 0x33;
    F8(editor, 0xdc62) = 2;
    FS16(editor, 0xdd08) = 0x1f;
    if (target_021a2b75 != 0)
        FS16(editor, 0xdd0a) = target_021a2c0c * 0x14 + 0x46;
    else if (F8(editor, 0x1c5d0) == 0 || F8(editor, 0x1c5d2) == 0)
        FS16(editor, 0xdd0a) = 0x6e;
    else
        FS16(editor, 0xdd0a) = F32(editor, 0x209ec) * 0x14 + 0x46;
    for (track = 0; track < 5; track++)
        SetControlVisibility(editor + 0xce94 + (track + 0xb) * 0x170, 0);
    SetControlVisibility(editor + 0xd8a4, 0);
    FS16(editor, 0x18128) = 0x20;
    FS16(editor, 0x18408) = 0x22;
    SetSpriteAnimationIndex(editor + 0x184bc, 0xb2);
    F8(editor, 0x181f2) = 1;
    F8(editor, 0x184d2) = 1;
    FS16(editor, 0x18298) = 0xe0;
    FS16(editor, 0x18578) = 0xe2;
    SetSpriteAnimationIndex(editor + 0x1862c, 0xb4);
    F8(editor, 0x18362) = 1;
    F8(editor, 0x18642) = 1;
    DoNothing_021f5ba0(editor, 0);
}
