/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define SetSpriteAnimationIndex target_0200aa2c
#define SetAnimationIfChanged target_0200aa6c
#define gMusicSong target_021a2c1c
#define SetSelectionPromptLayout target_02038880
#define ConfigurePromptPositions_0203822c target_0203822c
#define AnimatePromptText target_0203956c
#define SetSoundPatternColumnValue target_021f4d20
#define SetSoundSlotParameter target_021f4ca0
#define SetSoundSlotSelection target_021f4ce0
#define SetControlVisibility target_0200ea20
#define SetControlPositionAndRefresh target_0200ef44
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SetWidgetValueAndAnimate target_02039324
#define ResetInstrumentPickerSprites target_021deb10
#define UploadDrumPreviewTiles target_021def24
#define MemCopyAsm target_020956d8
#define ShowElementAtD4C target_02039834
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/music.h"

#define F8(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define FS16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define F32(p, o) (*(s32 *)((u8 *)(p) + (o)))

struct Pt {
    s32 x;
    s32 y;
};

extern "C" void *GetMessageString(void *, s32);
extern "C" void SetSelectionPromptLayout(void *, s32, s32, s32, s32, s32, s32, s32, s32, void *, void *, s32, s32, s32,
                                s32, s32, s32);
extern "C" void ConfigurePromptPositions_0203822c(void *, void *, Pt, Pt, Pt, Pt);
extern "C" void SetWidgetValueAndAnimate(void *, void *);
extern "C" void AnimatePromptText(void *, void *, s32);
extern "C" void ResetInstrumentPickerSprites(void *);
extern "C" void UploadDrumPreviewTiles(void *);
extern "C" void MemCopyAsm(void *, void *, s32);
extern "C" void SetSoundPatternColumnValue(void *, s32, s32);
extern "C" void SetSoundSlotParameter(void *, s32, s32);
extern "C" void SetSoundSlotSelection(void *, s32, s32);
extern "C" void SetSpriteAnimationIndex(void *, s32);
extern "C" void SetAnimationIfChanged(void *, s32);
extern "C" void SetControlVisibility(void *, s32);
extern "C" void SetControlPositionAndRefresh(void *, s32, s32);
extern "C" void MoveWidgetToAbsolutePositionAlt(void *, s32, s32, s32, s32);
extern "C" void ShowElementAtD4C(void *);

extern "C" u8 gMessageBank[];
extern "C" u8 target_0220a244[];
extern "C" MusicSong *gMusicSong;
extern "C" u8 target_0220ae9e[];
extern "C" u8 target_0220aea0[];
extern "C" u8 target_0220b09e[];
extern "C" u8 target_0220b0a0[];
extern "C" u8 target_0220ad1c[];

/* Track (0-3 melodic, 4 rhythm) whose setting is being changed. */
#define TRACK F32(scene, 0x209ec)
/* Which setting: 0 instrument (or drum kit), 1 volume, 2 pan. */
#define SETTING_KIND F32(scene, 0x209f0)

/* Point from the layout table target_0220a244, y shifted up by 0x70. */
#define MKPT(p, off)                                    \
    do {                                                \
        (p).x = F32(target_0220a244, (off));            \
        (p).y = F32(target_0220a244, (off) + 4) - 0x70; \
    } while (0)

/* Sets the flag at 0x1c5d0 and the sprite at 0xddbc: animation 0xb0 placed
 * at the track's row when the byte at 0x1c5d2 is set, else 0xae. */
#define TAIL()                                              \
    do {                                                    \
        F8(scene, 0x1c5d0) = 1;                             \
        if (F8(scene, 0x1c5d2) != 0) {                      \
            SetSpriteAnimationIndex(scene + 0xddbc, 0xb0);  \
            FS16(scene, 0xdd0a) = TRACK * 0x14 + 0x46;      \
        } else {                                            \
            SetSpriteAnimationIndex(scene + 0xddbc, 0xae);  \
            FS16(scene, 0xdd0a) = 0x6e;                     \
        }                                                   \
    } while (0)

/* A track's setting in a pattern of gMusicSong, read as an unsigned byte:
 * patterns[pattern].instrument/volume/pan[track]. Written byte-wise because
 * the member form compiles differently. instrument[4] is the drum kit. */
#define SETTING(pattern, track, offset) \
    F8((u8 *)gMusicSong + (pattern) * sizeof(MusicPattern) + (track), MUSIC_SONG_PATTERNS_OFFSET + (offset))

/* Copies one setting of the chosen track from every pattern slot to the
 * scene's table at `dst`, then backs up the whole song to 0x20a64. */
#define COPYLOOP(dst, field)                                   \
    do {                                                       \
        for (i = 0; i < (u8)gMusicSong->pattern_slots; i++)    \
            F8(scene + i, dst) = SETTING(i, TRACK, field);     \
        F8(scene, 0x2244b) = 1;                                \
        MemCopyAsm(gMusicSong, scene + 0x20a64, sizeof(MusicSong)); \
    } while (0)

/* Opens the picker for one setting of a track (TRACK) in the pattern at
 * the step after 0x1c5f0: instrument or drum kit, volume, or pan
 * (SETTING_KIND 0, 1, 2). Lays out the selection prompt, shows the current
 * value, copies that setting from every pattern slot to the scene's table
 * (0x20a00, 0x20a18 or 0x20a30), backs up the song to 0x20a64, and passes
 * the value on (SetSoundPatternColumnValue, SetSoundSlotParameter or
 * SetSoundSlotSelection). Finally moves the widgets at 0xabec and 0xb114. */
extern "C" void ov018_021f1fd4_usa_Function(u8 *scene)
{
    /* pattern holding step 0x1c5f0 + 1 (0x1c5f0 counts steps across the song) */
    s32 pattern = (F32(scene, 0x1c5f0) + 1) / MUSIC_STEPS;
    s32 i, v, track, n;
    void *message;
    s16 x, y;
    Pt p0, p1, p2, p3;

    switch (SETTING_KIND) {
    case 0:
        track = TRACK;
        message = GetMessageString(gMessageBank, track == 4 ? 0x160006 : 0x16000a);
        n = track == 4 ? 6 : 4;
        SetSelectionPromptLayout(scene, 1, 0, 0x1e, 0x15, 7, 1, 0x12, 2, scene + 0x2500, message, 0x220, n, 1, 2, 0xb, 0xc);
        MKPT(p0, 0x150);
        MKPT(p1, 0x148);
        MKPT(p2, 0x2a8);
        MKPT(p3, 0x2a0);
        ConfigurePromptPositions_0203822c(scene, scene + 0x25a8, p0, p1, p2, p3);
        track = TRACK;
        v = SETTING(pattern, track, MUSIC_PATTERN_INSTRUMENT_OFFSET);
        SetWidgetValueAndAnimate(scene, GetMessageString(gMessageBank, 0x130008 + v + (track == 4 ? 0x30 : 0)));
        F32(scene, 0xa814) = pattern;
        F32(scene, 0xa818) = TRACK;
        F8(scene, 0xa81c) = v;
        ResetInstrumentPickerSprites(scene + 0x25a8);
        if (TRACK == 4)
            UploadDrumPreviewTiles(scene + 0x25a8);
        COPYLOOP(0x20a00, MUSIC_PATTERN_INSTRUMENT_OFFSET);
        SetSoundPatternColumnValue(scene, (u8)TRACK, v);
        TAIL();
        if (F8(scene, 0x22459) == 0)
            ShowElementAtD4C(scene);
        break;
    case 1:
        message = GetMessageString(gMessageBank, 0x16000b);
        SetSelectionPromptLayout(scene, 6, 4, 0x14, 0x10, 8, 6, 0x10, 2, scene + 0x2500, message, 0x220, 0, 1, 2, 0xb, 0xc);
        MKPT(p0, 0x130);
        MKPT(p1, 0x128);
        MKPT(p2, 0x88);
        MKPT(p3, 0x260);
        ConfigurePromptPositions_0203822c(scene, scene + 0x1a3d4, p0, p1, p2, p3);
        F32(scene, 0x209f8) = SETTING(pattern, TRACK, MUSIC_PATTERN_VOLUME_OFFSET);
        AnimatePromptText(scene, GetMessageString(gMessageBank, F32(scene, 0x209f8) + 0x13004e), 0);
        v = F32(scene, 0x209f8);
        SetControlPositionAndRefresh(scene + 0x1abdc, FS16(target_0220ae9e, v << 6), FS16(target_0220aea0, v << 6));
        SetSpriteAnimationIndex(scene + 0x1ae14, (s16)(F32(scene, 0x209f8) + 0x6a));
        v = F32(scene, 0x209f8);
        if (v != 0) {
            SetSpriteAnimationIndex(scene + 0x1af84, (s16)(v + 0x6e));
            SetControlVisibility(scene + 0x1aebc, 1);
        } else {
            SetControlVisibility(scene + 0x1aebc, 0);
        }
        COPYLOOP(0x20a18, MUSIC_PATTERN_VOLUME_OFFSET);
        SetSoundSlotParameter(scene, (u8)TRACK, (u8)F32(scene, 0x209f8));
        TAIL();
        break;
    case 2:
        message = GetMessageString(gMessageBank, 0x160005);
        SetSelectionPromptLayout(scene, 6, 4, 0x14, 0x10, 8, 6, 0x10, 2, scene + 0x2500, message, 0x220, 0, 1, 2, 0xb, 0xc);
        MKPT(p0, 0x250);
        MKPT(p1, 0x240);
        MKPT(p2, 0x228);
        MKPT(p3, 0x218);
        ConfigurePromptPositions_0203822c(scene, scene + 0x1b02c, p0, p1, p2, p3);
        F32(scene, 0x209fc) = SETTING(pattern, TRACK, MUSIC_PATTERN_PAN_OFFSET);
        AnimatePromptText(scene, GetMessageString(gMessageBank, F32(scene, 0x209fc) + 0x130001), 0);
        v = F32(scene, 0x209fc);
        SetControlPositionAndRefresh(scene + 0x1b834, FS16(target_0220b09e, v << 6), FS16(target_0220b0a0, v << 6));
        FS16(scene, 0x1bb28) = FS16(scene + F32(scene, 0x209fc) * 0x170, 0x1b118);
        v = FS16(scene, 0x1bc54);
        if (F32(scene, 0x1c5cc) == 1) {
            switch (v) {
            case 0x62:
            case 0x66:
            case 0x68:
                SetAnimationIfChanged(scene + 0x1bbdc, 0x64);
                break;
            case 0x63:
            case 0x67:
            case 0x69:
                SetAnimationIfChanged(scene + 0x1bbdc, 0x65);
                break;
            }
        } else {
            switch (v) {
            case 0x64:
            case 0x66:
            case 0x68:
                SetAnimationIfChanged(scene + 0x1bbdc, 0x62);
                break;
            case 0x65:
            case 0x67:
            case 0x69:
                SetAnimationIfChanged(scene + 0x1bbdc, 0x63);
                break;
            }
        }
        COPYLOOP(0x20a30, MUSIC_PATTERN_PAN_OFFSET);
        SetSoundSlotSelection(scene, (u8)TRACK, (u8)F32(scene, 0x209fc));
        TAIL();
        break;
    }
    y = FS16(target_0220ad1c, 0x44);
    x = FS16(target_0220ad1c, 0x42);
    MoveWidgetToAbsolutePositionAlt(scene + 0xabec, x, y, 8, 4);
    MoveWidgetToAbsolutePositionAlt(scene + 0xb114, x, (s16)(y + 0x20), 8, 4);
    F8(scene, 0x1c5d1) = 0;
}
