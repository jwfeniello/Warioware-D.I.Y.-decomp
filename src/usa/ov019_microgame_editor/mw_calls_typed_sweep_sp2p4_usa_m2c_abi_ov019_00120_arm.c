/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ActivateButtonWithSound ov019_021f0008_usa_m2c_abi_sweep_sp2p4_natural
#define HandleEditorButtonRelease ov019_021f0064_usa_m2c_abi_sweep_sp2p4_natural
#define HandleEditorButtonPress ov019_021f019c_usa_m2c_abi_sweep_sp2p4_byte
#define PlaySoundEffect target_02005ba4
#define __dynamic_cast target_020b6384
#define SetEntryAnimation target_02011960
#define gTypeInfoCDisplayObject target_020c0544
#define gTypeInfoCSprite target_020c0588
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
#define NULL 0

void SetEntryAnimation();
/* Type descriptors for __dynamic_cast(object, from type, to type, -1). */
extern u8 gTypeInfoCDisplayObject[];
extern u8 gTypeInfoCSprite[];
u32 PlaySoundEffect();
void * __dynamic_cast();

#define SOUND_BUTTON_PRESS 0xD9
#define SOUND_BUTTON_RELEASE 0xDA

/* Plays the pressed animation (1) of `control`, when it casts to the
 * animated control type, and the button-press sound. */
void ActivateButtonWithSound(MicrogameEditor *editor, void *control) {
    void *animated;

    animated = control;
    if (animated != NULL) {
        animated = __dynamic_cast(animated, gTypeInfoCDisplayObject, gTypeInfoCSprite, -1);
    }
    if (animated != NULL) {
        SetEntryAnimation(animated, 0, 1);
    }
    PlaySoundEffect(editor->soundEffects, SOUND_BUTTON_PRESS);
}

/* When `control` is held, plays its released animation (0) and the
 * button-release sound. Returns the held bit when it is not held, otherwise
 * the result of PlaySoundEffect. */
u32 HandleEditorButtonRelease(MicrogameEditor *editor, EditorControl *control) {
    u32 held;
    void *animated;

    held = (u32) (control->touchState << 25) >> 31;  /* CONTROL_HELD */
    if (held == 0) {
        return held;
    }
    animated = control;
    if (animated != NULL) {
        animated = __dynamic_cast(animated, gTypeInfoCDisplayObject, gTypeInfoCSprite, -1);
    }
    if (animated != NULL) {
        SetEntryAnimation(animated, 0, 0);
    }
    return PlaySoundEffect(editor->soundEffects, SOUND_BUTTON_RELEASE);
}

/* Unless control 5 of the group at 0x1D538 is held, plays the pressed
 * animation of `control` and the button-press sound. Returns the held bit
 * when it is set, otherwise the result of PlaySoundEffect. */
u32 HandleEditorButtonPress(MicrogameEditor *editor, void *control) {
    u32 blocked;
    void *animated;

    animated = control;
    blocked = (u32) (editor->timeRangeControls[5].touchState << 25) >> 31;  /* CONTROL_HELD */
    if (blocked != 0) {
        return blocked;
    }
    if (animated != NULL) {
        animated = __dynamic_cast(animated, gTypeInfoCDisplayObject, gTypeInfoCSprite, -1);
    }
    if (animated != NULL) {
        SetEntryAnimation(animated, 0, 1);
    }
    return PlaySoundEffect(editor->soundEffects, SOUND_BUTTON_PRESS);
}
