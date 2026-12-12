/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EnterSongArrangementScene ov018_021ecf38_usa_Function
#define SetControlVisibility target_0200ea20
#define gMusicSong target_021a2c1c
#define SetEntryAnimation target_02011960
#define SelectArrangementSlot target_021f6df4
#define SetSoundEditorMode target_021f66a4
#define IsSoundPatternInactive_021ed3c8 target_021ed3c8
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
extern "C" u8 *gMusicSong;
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
#define SPR(a, i) ((a) + 0xe66c + (i) * 0x170)

extern "C" void EnterSongArrangementScene(u8 *a)
{
    u8 *p;
    s32 n, val, i, found;
    s16 h;

    if (target_021a2b75 == 0)
        target_021a2bfc = 0;
    target_021a2b6b = 0;
    a[0x1c9e4] = 0;
    target_021a2c08 = 0;
    target_021a2bf8 = 0;
    if (gMusicSong == 0) {
        u8 *q = FP(target_021cad24, 0xb2c);
        target_021a2c20 = q;
        gMusicSong = q + 0x100;
    }
    if (target_021a2b75 != 0) {
        BIG(a)->mode = 5;
        target_021a2bf4 = 0;
        target_021a2c0c = gMusicEditTrack;
    }
    p = FP(a, 0x10);
    n = F32(p, 0x6c) - 1;
    if (n >= 0)
        val = F32(p + n * 4, 0x4c);
    else
        val = -1;
    if (val == 10) {
        BIG(a)->mode = 5;
        a[0x1c9e4] = 1;
        target_021a2bf4 = 0;
        target_021a2b6a = 6;
        target_021a2b60 = 0;
        target_021a2c20 = target_021a5d24;
        gMusicSong = target_021a5e24;
    }
    InitSongArrangementScene(a);
    InitScorePlaybackView(a);
    SelectArrangementSlot(a, 0, 1);
    UpdateSongLengthTimeDigits(a);
    UpdateTempoIndexDigits(a);
    SetSoundEditorMode(a, 0);
    if (target_021a2b75 != 0 || a[0x1c9e4] != 0) {
        SetSoundEditorMode(a, 5);
        DrawEditorPromptBackground(a, a + 0x24d8, GetMessageString(gMessageBank, 0x16000c));
        SeekKeyframeToEnd(a + 0xca8);
        target_021a2bf4 = 0;
        for (i = 0; i < gMusicSong[6]; i++) {
            if (IsSoundPatternInactive_021ed3c8(*(u8 *volatile *)&gMusicSong, i) != 0) {
                target_021a2bf4 = i;
                break;
            }
        }
        SetEntryAnimation(SPR(a, target_021a2bfc), 0, 0);
        SelectSoundPattern(a, target_021a2bf4);
        SelectArrangementSlot(a, target_021a2bf4, 1);
        SetControlVisibility(a + 0xd174, 0);
        SetControlVisibility(a + 0xd2e4, 0);
    }
    if (target_021a2b75 == 0)
        return;
    p = SPR(a, target_021a2bfc + 0x19);
    F16(p, 0x164) = (F16(p, 0x164) & ~0xf000) | 0x1000;
    p = SPR(a, target_021a2bfc + 0x19);
    F8(p, 0x20) |= 0x80;
    SetControlVisibility(a + 0xc124, 1);
    SetControlVisibility(a + 0xc1fc, 0);
    SetControlVisibility(a + 0xc36c, 0);
    h = FS16(target_0220b5de, (target_021a2bfc + 0x19) << 6);
    val = GetArrangementBarX(a, target_021a2bfc);
    FS16(a, 0xc4f0) = h;
    FS16(a, 0xc4f2) = val;
    found = 0;
    target_021a2bf4 = 0;
    for (i = 0; i < gMusicSong[6]; i++) {
        if (i == target_021a2bfc)
            continue;
        if (IsSoundPatternInactive_021ed3c8(*(u8 *volatile *)&gMusicSong, i) != 0) {
            found = 1;
            target_021a2bf4 = i;
            break;
        }
    }
    SetEntryAnimation(a + 0xe66c, 0, 0);
    SetEntryAnimation(SPR(a, target_021a2bfc), 0, 0);
    SelectSoundPattern(a, target_021a2bf4);
    SelectArrangementSlot(a, target_021a2bf4, 1);
    if (found)
        return;
    SetControlVisibility(a + 0xc724, 0);
    SetControlVisibility(a + 0xdcf4, 0);
    SetControlVisibility(a + 0x12e4c, 0);
    SetControlVisibility(a + 0xda14, 0);
    SetControlVisibility(a + 0xdb84, 0);
    SetControlVisibility(a + 0x12cdc, 0);
    SetEntryAnimation(SPR(a, target_021a2bf4), 0, 0);
}
