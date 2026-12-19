/* WarioWare D.I.Y. USA ov013 021e0dc0: reset grid state (hand written). */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearEditedSong ov013_021e0dc0_usa_Function
#define gSaveWriteRecord target_021cb850
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define gRecordHomeHandlers target_021e3440
#define InitBlankMusicPattern target_0202e688
#define MoveDisplayObjectTo target_0200f084
#define SetEntryAnimation target_02011960
#define InitTempoTiming target_020346e8
#define PositionArrangementTimelineMarkers target_021e1d4c
#define ClearMotion target_0200d814
#define ShowRecordSongLength target_021e1f64
#define ShowRecordPlaybackTime target_021e1e60
#define PlaySoundEffect target_02005ba4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned short u16;
typedef unsigned char u8;

#define P(o) ((u8 *)self + (o))
#define W(o) (*(s32 *)P(o))
#define H(p) (*(u16 *)(p))

extern "C" {
void InitBlankMusicPattern(...);
void SetControlVisibility(...);
void SetSpriteAnimationIndex(...);
void MoveDisplayObjectTo(...);
void SetEntryAnimation(...);
void InitTempoTiming(...);
void PositionArrangementTimelineMarkers(...);
void ClearMotion(...);
void ShowRecordSongLength(...);
void ShowRecordPlaybackTime(...);
void PlaySoundEffect(...);

extern u8 *gSaveWriteRecord;
extern u8 gRecordHomeHandlers[];
extern u8 target_0219f010[];

/* Yes to "Delete this music?": empties all 24 patterns, sets the song
 * option, tempo and length back to their defaults, stops the preview and
 * redraws the song page with the delete sound. */
void ClearEditedSong(void *self)
{
    s32 i;
    u8 *g = gSaveWriteRecord;
    u8 *a = P(0x30c8);
    u8 *b = P(0x7a40);
    for (i = 0; i < 0x18; i++)
        InitBlankMusicPattern(g + 0x107 + i * 0x114);
    g[0x100] = 0;
    g[0x101] = 6;
    g[0x102] = 0x18;
    SetControlVisibility(P(0x5b50), 1);
    SetControlVisibility(P(0x5d98), 0);
    for (i = 0; i < 0x18; i++) {
        u8 *e;
        SetSpriteAnimationIndex(b + (i + 0x18) * 0x170 + 0xc8, 0xaa);
        e = a + i * 0x170;
        SetSpriteAnimationIndex(e + 0xc8, i != 0 ? 0x63 : 0x64);
        SetControlVisibility(e, 1);
    }
    SetSpriteAnimationIndex(P(0xc2e8), (s16)(gSaveWriteRecord[0x101] + 0x65));
    MoveDisplayObjectTo(P(0xc390), 0xa0, -0x15, 8, 4);
    *(s16 *)P(0x6bb4) = *(s16 *)(P(0x7a54) + (gSaveWriteRecord[0x102] + 0x17) * 0x170) + 0xd;
    *(s16 *)P(0x6bb6) = *(s16 *)(P(0x7a56) + (gSaveWriteRecord[0x102] + 0x17) * 0x170) - 0x20;
    if (*P(0x18628) != 0) {
        s32 x, y;
        SetEntryAnimation(P(0x54b8), 0, 0);
        x = *(s32 *)(gRecordHomeHandlers + 0x58);
        y = *(s32 *)(gRecordHomeHandlers + 0x5c) - 0x70;
        W(0x5524) = x;
        W(0x5528) = y;
        *P(0x18628) = 0;
    }
    target_0219f010[0xd3] = 0;
    InitTempoTiming(P(0x1862c), 0);
    PositionArrangementTimelineMarkers(self);
    ClearMotion(P(0x6d34));
    SetSpriteAnimationIndex(P(0x6dd8), gSaveWriteRecord[0x100] != 0 ? 0x4f : 0x4c);
    ShowRecordSongLength(self);
    ShowRecordPlaybackTime(self);
    for (i = 0; i < 0x18; i++) {
        u8 *h1 = b + (i + 0x18) * 0x170 + 0x164;
        u8 *h2 = a + i * 0x170 + 0x164;
        if (i >= gSaveWriteRecord[0x102]) {
            H(h1) = (H(h1) & ~0xf000) | 0x2000;
            H(h2) = (H(h2) & ~0xf000) | 0x2000;
        } else {
            H(h1) = H(h1) & ~0xf000;
            H(h2) = H(h2) & ~0xf000;
        }
    }
    PlaySoundEffect(P(0x2578), 0x24);
}
}
