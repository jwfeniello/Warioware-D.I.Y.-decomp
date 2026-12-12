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

extern s32 gMusicEditTrack;
extern u8 target_020c0b57;
void SetSpriteAnimationIndex(void *, s16);

void UpdateTrackIndicatorSprite(void *arg0) {
    s32 var_r1;
    s32 var_r1_2;

    if ((target_020c0b57 != 0) && (M2C_FIELD(arg0, u8 *, 0x2BE68) == 0)) {
        var_r1 = 0xAB;
    } else {
        var_r1 = 0x99;
    }
    SetSpriteAnimationIndex(arg0 + 0xA94C, var_r1);
    if ((target_020c0b57 != 0) && (M2C_FIELD(arg0, u8 *, 0x2BE68) == 0)) {
        var_r1_2 = (gMusicEditTrack * 0x18) + 0x3A;
    } else {
        var_r1_2 = 0x72;
    }
    M2C_FIELD(arg0, s16 *, 0xA89A) = var_r1_2;
}

