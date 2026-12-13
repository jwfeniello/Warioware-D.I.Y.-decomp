/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectArrangementVolumeOption ov018_021f2a60_usa_object_fields
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define SetSongTrackVolume target_021f4ca0
#define PlaySoundEffect target_02005ba4
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define AnimatePromptTextFromTable target_02037cf8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

void PlaySoundEffect(MusicSound *, s32);
void SetSpriteAnimationIndex(u8 *, s16);
void SetControlVisibility(MusicWidget *, s32);
void MoveWidgetToAbsolutePositionAlt(MusicWidget *, s16, s32, u16, u8);
void AnimatePromptTextFromTable(ArrangementScene *, MusicWidget *, s32, s32);
void SetSongTrackVolume(ArrangementScene *, u8, u8);

#define ANIM_VOLUME 0x6A     /* volumePicker[6]: + volume index */
#define ANIM_VOLUME_BAR 0x6E /* volumePicker[7]: + volume index, hidden at 0 */
#define SOUND_SELECT 0xE

/* Volume option handler of the picker panel volumePickerList: if `option`'s value
 * (volume index 0-4) is not pickerVolume, animates the prompt text, stores
 * it, slides the cursor volumePicker[5] onto the option, updates the
 * volume sprites volumePicker[6] and [7] ([7] hidden at volume 0), writes
 * the volume to every pattern's volume[pickerTrack] (SetSongTrackVolume)
 * and plays sound 14. */
void SelectArrangementVolumeOption(ArrangementScene *scene, MusicWidget *option) {
    s32 volume;
    u8 value;

    value = option->value;
    if (scene->pickerVolume != value) {
        AnimatePromptTextFromTable(scene, option, 0, 0);
        scene->pickerVolume = (s32) value;
        MoveWidgetToAbsolutePositionAlt(&scene->volumePicker[5], option->x, (s32) option->y, 8U, 4U);
        SetSpriteAnimationIndex(scene->volumePicker[6].image, (s16) (scene->pickerVolume + ANIM_VOLUME));
        volume = scene->pickerVolume;
        if (volume != 0) {
            SetSpriteAnimationIndex(scene->volumePicker[7].image, (s16) (volume + ANIM_VOLUME_BAR));
            SetControlVisibility(&scene->volumePicker[7], 1);
        } else {
            SetControlVisibility(&scene->volumePicker[7], 0);
        }
        SetSongTrackVolume(scene, (u32)scene->pickerTrack, (u32)scene->pickerVolume);
        PlaySoundEffect(&scene->soundEffects, SOUND_SELECT);
    }
}
