/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AnimateTrackSliderTowardValue ov018_021e92bc_usa_switch_mode
#define SetAnimationIfChanged target_0200aa6c
#define gMusicEditTrack target_021a2c48
#define ResetTrackPan target_021ebd6c_a3
#define _s32_div_f target_020b3f68
#define gMusicEditPatternIndex target_021a2bac
#define gMusicEditSong target_021a2c50
#define DynamicCast target_020b6384
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/music.h"
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

extern s32 target_020c0544;
extern s32 target_020c0588;
extern s32 gMusicEditPatternIndex;
extern s32 gMusicEditTrack;
extern s32 gMusicEditSong; /* MusicSong *, used as an integer here */
s32 _s32_div_f(s32, s32);
s32 DynamicCast(s32 *, M2C_UNK *, M2C_UNK *, s32);
void  ResetTrackPan(s32, s32, s32);
void SetAnimationIfChanged(void *, s32);

/* Pan index (unsigned byte) of the edited track in the edited pattern. */
#define EDIT_TRACK_PAN M2C_FIELD(((u8 *)(gMusicEditSong + (gMusicEditPatternIndex * 0x114))) + (s32)(gMusicEditTrack),     u8 *, MUSIC_SONG_PATTERNS_OFFSET + MUSIC_PATTERN_PAN_OFFSET)
/* s16 at +0x14 of each pan option control (0x170 bytes apart from editor
 * +0x2108c, option = pan + 2): the option's x position. */
#define PAN_OPTION_X(editor, pan) M2C_FIELD((((pan) + 2) * 0x170) + (editor), s16 *, 0x210A0)

/* Moves the pan slider knob (`slider`, x at +0x14) 2 px per call toward the
 * x of the option for the track's pan. While moving it sets animation
 * 0x7E-0x81 (by direction and by whether editor +0x2B740 is 1) and calls
 * ResetTrackPan with (x - 0x80) * 64 / 48. Once there, it swaps the moving
 * animation for a resting one: 0x7C/0x7D when editor +0x2B740 is 1, else
 * 0x7A/0x7B (the animation at object +0x140 picks which of the pair). */
void AnimateTrackSliderTowardValue(s32 editor, void *slider) {
    u32 target_x;
    s16 anim;
    u32 anim_from_7a;
    u32 anim_from_7c;
    void *sprite;
    void *sprite_2;
    void *object;
    s16 x;

    object = slider;
    if (slider != NULL) {
        object = (void *) DynamicCast((s32 *) object, &target_020c0544, &target_020c0588, -1);
    }
    x = M2C_FIELD(slider, s16 *, 0x14);
    target_x = PAN_OPTION_X(editor, EDIT_TRACK_PAN);
    if (target_x == x) {
        if (M2C_FIELD(editor, s32 *, 0x2B740) == 1) {
            anim = M2C_FIELD(object, s16 *, 0x140);
            anim_from_7a = anim - 0x7A;
            switch (anim_from_7a) {
            case 0:
            case 4:
            case 6:
                SetAnimationIfChanged(object + 0xC8, 0x7C);
                return;
            case 1:
            case 5:
            case 7:
                SetAnimationIfChanged(object + 0xC8, 0x7D);
                return;
            }
        } else {
            anim = M2C_FIELD(object, s16 *, 0x140);
            anim_from_7c = anim - 0x7C;
            switch (anim_from_7c) {
            default:
                break;
            case 0:
            case 2:
            case 4:
                SetAnimationIfChanged(object + 0xC8, 0x7A);
                return;
            case 1:
            case 3:
            case 5:
                SetAnimationIfChanged(object + 0xC8, 0x7B);
                return;
            }
        }
    } else {
        if ((s32) x < (s32) target_x) {
            M2C_FIELD(slider, s16 *, 0x14) = (s16) (x + 2);
            sprite = object + 0xC8;
            if (M2C_FIELD(editor, s32 *, 0x2B740) == 1) {
                SetAnimationIfChanged(sprite, 0x81);
            } else {
                SetAnimationIfChanged(sprite, 0x7F);
            }
            ResetTrackPan(editor, gMusicEditTrack, _s32_div_f((M2C_FIELD(slider, s16 *, 0x14) - 0x80) << 6, 0x30));
            return;
        }
        if ((s32) x <= (s32) target_x) {
            return;
        }
        M2C_FIELD(slider, s16 *, 0x14) = (s16) (x - 2);
        sprite_2 = object + 0xC8;
        if (M2C_FIELD(editor, s32 *, 0x2B740) == 1) {
            SetAnimationIfChanged(sprite_2, 0x80);
        } else {
            SetAnimationIfChanged(sprite_2, 0x7E);
        }
        ResetTrackPan(editor, gMusicEditTrack, _s32_div_f((M2C_FIELD(slider, s16 *, 0x14) - 0x80) << 6, 0x30));
    }
}
