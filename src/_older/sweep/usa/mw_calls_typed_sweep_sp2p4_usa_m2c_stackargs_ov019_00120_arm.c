/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ActivateButtonWithSound ov019_021f0008_usa_m2c_stackargs_sweep_sp2p4_natural
#define HandleEditorButtonRelease ov019_021f0064_usa_m2c_stackargs_sweep_sp2p4_natural
#define HandleEditorButtonPress ov019_021f019c_usa_m2c_stackargs_sweep_sp2p4_byte
#define __dynamic_cast target_020b6384
#define gTypeInfoCDisplayObject target_020c0544
#define gTypeInfoCSprite target_020c0588
#define PlaySoundEffect target_02005ba4
#define SetEntryAnimation target_02011960
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/microgame_editor.h"
#define NULL 0

/* Type descriptors for __dynamic_cast: the touched object is cast to the
 * button class before its animation is set. */
extern s32 gTypeInfoCDisplayObject;
extern s32 gTypeInfoCSprite;
s32 __dynamic_cast(s32 *, M2C_UNK *, M2C_UNK *, s32);
void PlaySoundEffect(void *, s32);
void SetEntryAnimation(void *, s32, s32);

#define SOUND_BUTTON_PRESS 0xD9
#define SOUND_BUTTON_RELEASE 0xDA

/* Shows `button` pressed (entry animation 0, pressed) when it is a button,
 * and plays the press sound. */
void ActivateButtonWithSound(MicrogameEditor *editor, void *button) {
    void *cast;

    cast = button;
    if (cast != NULL) {
        cast = (void *) __dynamic_cast((s32 *) cast, &gTypeInfoCDisplayObject, &gTypeInfoCSprite, -1);
    }
    if (cast != NULL) {
        SetEntryAnimation(cast, 0, 1);
    }
    PlaySoundEffect(editor->soundEffects, SOUND_BUTTON_PRESS);
}

/* While `button` is held, shows it released and plays the release sound. */
void HandleEditorButtonRelease(MicrogameEditor *editor, EditorControl *button) {
    void *cast;

    cast = button;
    if (((u32) (button->touchState << 25) >> 31) == 0) {  /* CONTROL_HELD, read as a bit field */
        return;
    }
    if (cast != NULL) {
        cast = (void *) __dynamic_cast((s32 *) cast, &gTypeInfoCDisplayObject, &gTypeInfoCSprite, -1);
    }
    if (cast != NULL) {
        SetEntryAnimation(cast, 0, 0);
    }
    PlaySoundEffect(editor->soundEffects, SOUND_BUTTON_RELEASE);
}

/* As ActivateButtonWithSound, but does nothing while control 1D538[5] is
 * held. */
void HandleEditorButtonPress(MicrogameEditor *editor, void *button) {
    void *cast;

    cast = button;
    if (((u32) (editor->timeRangeControls[5].touchState << 25) >> 31) != 0) {  /* CONTROL_HELD */
        return;
    }
    if (cast != NULL) {
        cast = (void *) __dynamic_cast((s32 *) cast, &gTypeInfoCDisplayObject, &gTypeInfoCSprite, -1);
    }
    if (cast != NULL) {
        SetEntryAnimation(cast, 0, 1);
    }
    PlaySoundEffect(editor->soundEffects, SOUND_BUTTON_PRESS);
}
