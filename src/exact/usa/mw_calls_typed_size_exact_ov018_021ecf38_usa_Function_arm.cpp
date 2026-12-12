/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EnterSongArrangementScene ov018_021ecf38_usa_Function
#define SetControlVisibility target_0200ea20
#define gMusicSong target_021a2c1c
#define SetEntryAnimation target_02011960
#define SelectArrangementSlot target_021f6df4
#define IsSoundPatternInactive_021ed3c8 target_021ed3c8
#define SetSoundEditorMode target_021f66a4
#define SelectSoundPattern target_021f6550
#define InitSongArrangementScene target_021ed9a0
#define InitScorePlaybackView target_021f5fec
#define UpdateSongLengthTimeDigits target_021f38f0
#define UpdateTempoIndexDigits target_021f3698
#define GetMessageString target_0200c3cc
#define DrawEditorPromptBackground target_02038ca0
#define SeekKeyframeToEnd target_0200d3d8
#define GetArrangementBarX target_021f44b0
#define gMusicEditTrack target_021a2c48
#define gMessageBank target_021a2760
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/music.h"

#define F8(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define F16(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define FS16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define F32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define FP(p, o) (*(u8 **)((u8 *)(p) + (o)))

extern "C" void InitSongArrangementScene(void *);
extern "C" void InitScorePlaybackView(void *);
extern "C" void SelectArrangementSlot(void *, s32, s32);
extern "C" void UpdateSongLengthTimeDigits(void *);
extern "C" void UpdateTempoIndexDigits(void *);
extern "C" void SetSoundEditorMode(void *, s32);
extern "C" void *GetMessageString(void *, s32);
extern "C" void DrawEditorPromptBackground(void *, void *, void *);
extern "C" void SeekKeyframeToEnd(void *);
extern "C" s32 IsSoundPatternInactive_021ed3c8(void *, s32);
extern "C" void SetEntryAnimation(void *, s32, s32);
extern "C" void SelectSoundPattern(void *, s32);
extern "C" void SetControlVisibility(void *, s32);
extern "C" s32 GetArrangementBarX(void *, s32);

extern "C" u8 target_021a2b75;
extern "C" MusicSong *gMusicSong;
extern "C" s32 target_021a2bfc;
extern "C" u8 target_021a2b6b;
extern "C" s32 target_021a2c08;
extern "C" s32 target_021a2bf8;
extern "C" u8 target_021cad24[];
extern "C" u8 *target_021a2c20;
extern "C" s32 gMusicEditTrack;
extern "C" s32 target_021a2c0c;
extern "C" s32 target_021a2bf4;
extern "C" u8 target_021a2b6a;
extern "C" u8 target_021a2b60;
extern "C" u8 target_021a5d24[];
extern "C" u8 target_021a5e24[];
extern "C" u8 gMessageBank[];
extern "C" u8 target_0220b5de[];

struct Big { u8 pad[0x1c5cc]; s32 mode; u8 pad2[0x1c9e4 - 0x1c5d0]; u8 flag; };
#define BIG(a) ((Big *)(a))
/* Widget i of an array of 0x170-byte widgets at 0xE66C (one per arrangement
 * slot from index 0; index slot + 0x19 is used below too). */
#define SPR(a, i) ((a) + 0xe66c + (i) * 0x170)

/* Sets up the song arrangement screen of the music editor. If gMusicSong is
 * not set yet, it becomes the song of the record at target_021cad24+0xB2C
 * (record + 0x100). If the last entry of the int list in the object at
 * editor+0x10 (entries at 0x4C, count at 0x6C) is 10,
 * the editor works on the song at target_021a5e24 instead (record
 * target_021a5d24) and byte 0x1C9E4 is set. In that case, or if
 * target_021a2b75 is set, the editor goes to mode 5 and the first pattern slot
 * for which IsSoundPatternInactive_021ed3c8 is true gets selected; with
 * target_021a2b75 set, that search skips the current slot (target_021a2bfc),
 * and if it finds nothing several controls are hidden. */
extern "C" void EnterSongArrangementScene(u8 *editor)
{
    u8 *p;
    s32 n, val, i, found;
    s16 h;

    if (target_021a2b75 == 0)
        target_021a2bfc = 0;
    target_021a2b6b = 0;
    editor[0x1c9e4] = 0;
    target_021a2c08 = 0;
    target_021a2bf8 = 0;
    if (gMusicSong == 0) {
        u8 *record = FP(target_021cad24, 0xb2c);
        target_021a2c20 = record;
        gMusicSong = (MusicSong *)(record + 0x100); /* a record's song is at +0x100 */
    }
    if (target_021a2b75 != 0) {
        BIG(editor)->mode = 5;
        target_021a2bf4 = 0;
        target_021a2c0c = gMusicEditTrack;
    }
    p = FP(editor, 0x10);
    n = F32(p, 0x6c) - 1;
    if (n >= 0)
        val = F32(p + n * 4, 0x4c);
    else
        val = -1;
    if (val == 10) {
        BIG(editor)->mode = 5;
        editor[0x1c9e4] = 1;
        target_021a2bf4 = 0;
        target_021a2b6a = 6;
        target_021a2b60 = 0;
        target_021a2c20 = target_021a5d24;
        gMusicSong = (MusicSong *)target_021a5e24;
    }
    InitSongArrangementScene(editor);
    InitScorePlaybackView(editor);
    SelectArrangementSlot(editor, 0, 1);
    UpdateSongLengthTimeDigits(editor);
    UpdateTempoIndexDigits(editor);
    SetSoundEditorMode(editor, 0);
    if (target_021a2b75 != 0 || editor[0x1c9e4] != 0) {
        SetSoundEditorMode(editor, 5);
        DrawEditorPromptBackground(editor, editor + 0x24d8, GetMessageString(gMessageBank, 0x16000c));
        SeekKeyframeToEnd(editor + 0xca8);
        target_021a2bf4 = 0;
        for (i = 0; i < (u8)gMusicSong->pattern_slots; i++) {
            /* gMusicSong is re-read through editor volatile access to match. */
            if (IsSoundPatternInactive_021ed3c8(*(MusicSong *volatile *)&gMusicSong, i) != 0) {
                target_021a2bf4 = i;
                break;
            }
        }
        SetEntryAnimation(SPR(editor, target_021a2bfc), 0, 0);
        SelectSoundPattern(editor, target_021a2bf4);
        SelectArrangementSlot(editor, target_021a2bf4, 1);
        SetControlVisibility(editor + 0xd174, 0);
        SetControlVisibility(editor + 0xd2e4, 0);
    }
    if (target_021a2b75 == 0)
        return;
    p = SPR(editor, target_021a2bfc + 0x19);
    F16(p, 0x164) = (F16(p, 0x164) & ~0xf000) | 0x1000;
    p = SPR(editor, target_021a2bfc + 0x19);
    F8(p, 0x20) |= 0x80;
    SetControlVisibility(editor + 0xc124, 1);
    SetControlVisibility(editor + 0xc1fc, 0);
    SetControlVisibility(editor + 0xc36c, 0);
    h = FS16(target_0220b5de, (target_021a2bfc + 0x19) << 6);
    val = GetArrangementBarX(editor, target_021a2bfc);
    FS16(editor, 0xc4f0) = h;
    FS16(editor, 0xc4f2) = val;
    found = 0;
    target_021a2bf4 = 0;
    for (i = 0; i < (u8)gMusicSong->pattern_slots; i++) {
        if (i == target_021a2bfc)
            continue;
        if (IsSoundPatternInactive_021ed3c8(*(MusicSong *volatile *)&gMusicSong, i) != 0) {
            found = 1;
            target_021a2bf4 = i;
            break;
        }
    }
    SetEntryAnimation(editor + 0xe66c, 0, 0);
    SetEntryAnimation(SPR(editor, target_021a2bfc), 0, 0);
    SelectSoundPattern(editor, target_021a2bf4);
    SelectArrangementSlot(editor, target_021a2bf4, 1);
    if (found)
        return;
    SetControlVisibility(editor + 0xc724, 0);
    SetControlVisibility(editor + 0xdcf4, 0);
    SetControlVisibility(editor + 0x12e4c, 0);
    SetControlVisibility(editor + 0xda14, 0);
    SetControlVisibility(editor + 0xdb84, 0);
    SetControlVisibility(editor + 0x12cdc, 0);
    SetEntryAnimation(SPR(editor, target_021a2bf4), 0, 0);
}
