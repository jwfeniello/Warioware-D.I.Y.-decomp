/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AnimateTrackSliderTowardValue ov018_021e92bc_usa_switch_mode
#define SetSpriteAnimationIfChanged target_0200aa6c
#define gMusicEditTrack target_021a2c48
#define ResetTrackPan target_021ebd6c_a3
#define __dynamic_cast target_020b6384
#define _s32_div_f target_020b3f68
#define gTypeInfoCDisplayObject target_020c0544
#define gTypeInfoCSprite target_020c0588
#define gMusicEditPatternIndex target_021a2bac
#define gMusicEditSong target_021a2c50
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"
#define NULL 0

extern s32 gTypeInfoCDisplayObject; /* __dynamic_cast type descriptors */
extern s32 gTypeInfoCSprite;
extern s32 gMusicEditPatternIndex;
extern s32 gMusicEditTrack;
extern s32 gMusicEditSong; /* MusicSong *, used as an integer here */
s32 _s32_div_f(s32, s32);
MusicWidget *__dynamic_cast(MusicWidget *, s32 *, s32 *, s32);
void  ResetTrackPan(NoteEditor *, s32, s32);
void SetSpriteAnimationIfChanged(void *, s32);

/* Pan index (unsigned byte) of the edited track in the edited pattern, with
 * the song address as an integer, as the retail code computes it. */
#define EDIT_TRACK_BASE ((u8 *)(gMusicEditSong + gMusicEditPatternIndex * MUSIC_PATTERN_SIZE) + gMusicEditTrack)
#define EDIT_TRACK_PAN (*(u8 *)(EDIT_TRACK_BASE + MUSIC_SONG_PATTERNS_OFFSET + MUSIC_PATTERN_PAN_OFFSET))

/* Animations of the pan slider's figure: each is a pair, even facing left,
 * odd facing right; the _PLAYING ones are used while playState is 1. */
#define ANIM_IDLE 0x7A
#define ANIM_IDLE_PLAYING 0x7C
#define ANIM_WALK 0x7E
#define ANIM_WALK_PLAYING 0x80

#define PAN_CENTRE_X 0x80

/* Moves the pan slider (`slider`) 2 px per call toward the x of the pan
 * picker option for the track's pan (panPicker[2 + pan]). While moving
 * it shows a walking animation facing the direction of travel and sets the
 * track's pan to (x - 128) * 64 / 48 (ResetTrackPan). Once there, it
 * replaces the walking animation with the idle one facing the same way;
 * when playState changes, it also swaps the idle animation for the other
 * set. */
void AnimateTrackSliderTowardValue(NoteEditor *editor, MusicWidget *slider) {
    u32 target_x;
    s16 anim;
    u32 anim_from_idle;
    u32 anim_from_idle_playing;
    void *sprite;
    void *sprite_2;
    MusicWidget *object;
    s16 x;

    object = slider;
    if (slider != NULL) {
        object = __dynamic_cast(object, &gTypeInfoCDisplayObject, &gTypeInfoCSprite, -1);
    }
    x = slider->x;
    target_x = editor->panPicker[2 + EDIT_TRACK_PAN].x;
    if (target_x == x) {
        if (editor->playState == 1) {
            anim = object->animation;
            anim_from_idle = anim - ANIM_IDLE;
            switch (anim_from_idle) {
            case ANIM_IDLE - ANIM_IDLE:
            case ANIM_WALK - ANIM_IDLE:
            case ANIM_WALK_PLAYING - ANIM_IDLE:
                SetSpriteAnimationIfChanged(object->image, ANIM_IDLE_PLAYING);
                return;
            case ANIM_IDLE + 1 - ANIM_IDLE:
            case ANIM_WALK + 1 - ANIM_IDLE:
            case ANIM_WALK_PLAYING + 1 - ANIM_IDLE:
                SetSpriteAnimationIfChanged(object->image, ANIM_IDLE_PLAYING + 1);
                return;
            }
        } else {
            anim = object->animation;
            anim_from_idle_playing = anim - ANIM_IDLE_PLAYING;
            switch (anim_from_idle_playing) {
            default:
                break;
            case ANIM_IDLE_PLAYING - ANIM_IDLE_PLAYING:
            case ANIM_WALK - ANIM_IDLE_PLAYING:
            case ANIM_WALK_PLAYING - ANIM_IDLE_PLAYING:
                SetSpriteAnimationIfChanged(object->image, ANIM_IDLE);
                return;
            case ANIM_IDLE_PLAYING + 1 - ANIM_IDLE_PLAYING:
            case ANIM_WALK + 1 - ANIM_IDLE_PLAYING:
            case ANIM_WALK_PLAYING + 1 - ANIM_IDLE_PLAYING:
                SetSpriteAnimationIfChanged(object->image, ANIM_IDLE + 1);
                return;
            }
        }
    } else {
        if ((s32) x < (s32) target_x) {
            slider->x = (s16) (x + 2);
            sprite = object->image;
            if (editor->playState == 1) {
                SetSpriteAnimationIfChanged(sprite, ANIM_WALK_PLAYING + 1);
            } else {
                SetSpriteAnimationIfChanged(sprite, ANIM_WALK + 1);
            }
            ResetTrackPan(editor, gMusicEditTrack, _s32_div_f((slider->x - PAN_CENTRE_X) << 6, 0x30));
            return;
        }
        if ((s32) x <= (s32) target_x) {
            return;
        }
        slider->x = (s16) (x - 2);
        sprite_2 = object->image;
        if (editor->playState == 1) {
            SetSpriteAnimationIfChanged(sprite_2, ANIM_WALK_PLAYING);
        } else {
            SetSpriteAnimationIfChanged(sprite_2, ANIM_WALK);
        }
        ResetTrackPan(editor, gMusicEditTrack, _s32_div_f((slider->x - PAN_CENTRE_X) << 6, 0x30));
    }
}
