/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateTrackIndicatorSprite ov018_021eb0cc_usa_local
#define gMusicEditTrack target_021a2c48
#define SetSpriteAnimationIndex target_0200aa2c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern s32 gMusicEditTrack; /* 0-3 melodic, 4 rhythm */
extern u8 target_020c0b57;
void SetSpriteAnimationIndex(void *, s16);

/* Sets the track indicator: while target_020c0b57 is set and the byte at
 * editor + 0x2BE68 is clear, it uses animation 0xAB and moves (short at
 * 0xA89A) to 0x3A + 24 per track of gMusicEditTrack; otherwise animation
 * 0x99 at 0x72. */
void UpdateTrackIndicatorSprite(void *editor) {
    s32 animation;
    s32 position;

    if ((target_020c0b57 != 0) && (M2C_FIELD(editor, u8 *, 0x2BE68) == 0)) {
        animation = 0xAB;
    } else {
        animation = 0x99;
    }
    SetSpriteAnimationIndex(editor + 0xA94C, animation);
    if ((target_020c0b57 != 0) && (M2C_FIELD(editor, u8 *, 0x2BE68) == 0)) {
        position = (gMusicEditTrack * 0x18) + 0x3A;
    } else {
        position = 0x72;
    }
    M2C_FIELD(editor, s16 *, 0xA89A) = position;
}
