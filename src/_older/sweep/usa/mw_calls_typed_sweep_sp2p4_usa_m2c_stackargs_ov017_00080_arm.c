/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartScrollArrowYNegative ov017_021eb670_usa_m2c_stackargs_sweep_sp2p4_byte
#define ResetButtonAndStopSound ov017_021eb6fc_usa_m2c_stackargs_sweep_sp2p4_byte
#define StartScrollArrowYPositive ov017_021eb764_usa_m2c_stackargs_sweep_sp2p4_byte
#define StartScrollArrowXNegative ov017_021eb810_usa_m2c_stackargs_sweep_sp2p4_byte
#define StartScrollArrowXPositive ov017_021eb8a8_usa_m2c_stackargs_sweep_sp2p4_byte
#define DynamicCast target_020b6384
#define gTypeInfoCDisplayObject target_020c0544
#define gTypeInfoCSprite target_020c0588
#define SetEntryAnimation target_02011960
#define PlaySoundEffect target_02005ba4
#define PlaySoundOnce target_02005bbc
#define StopSoundHandle_02005be0 target_02005be0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"
#define NULL 0

extern s32 gTypeInfoCDisplayObject; /* RTTI descriptors for DynamicCast */
extern s32 gTypeInfoCSprite;
void *DynamicCast(void *, s32 *, s32 *, s32);
void PlaySoundEffect(GraphicsSound *, s32);
void PlaySoundOnce(GraphicsSound *, s32);
void StopSoundHandle_02005be0(GraphicsSound *, s32);
void SetEntryAnimation(void *, s32, s32);

/* Press handlers of the four scroll arrows. While the arrow is held each
 * plays sound effect 0x31, starts sound 0xA7 on arrowScrollSound unless it
 * plays already, shows the arrow pressed (animation 1) and sets the scroll
 * direction on its axis. ResetButtonAndStopSound undoes it. */

void StartScrollArrowYNegative(GraphicsEditor *editor, GraphicsWidget *button) {
    void *entry;

    entry = button;
    if (button->held == 0) {
        return;
    }
    PlaySoundEffect(&editor->soundEffects, 0x31);
    PlaySoundOnce(&editor->arrowScrollSound, 0xA7);
    if (entry != NULL) {
        entry = DynamicCast(entry, &gTypeInfoCDisplayObject, &gTypeInfoCSprite, -1);
    }
    if (entry != NULL) {
        SetEntryAnimation(entry, 0, 1);
    }
    editor->arrowDirY = -1;
}

/* Release handler of the scroll arrows: shows the arrow released
 * (animation 0), clears both scroll directions and stops arrowScrollSound. */
void ResetButtonAndStopSound(GraphicsEditor *editor, GraphicsWidget *button) {
    void *entry;

    entry = button;
    if (entry != NULL) {
        entry = DynamicCast(entry, &gTypeInfoCDisplayObject, &gTypeInfoCSprite, -1);
    }
    if (entry != NULL) {
        SetEntryAnimation(entry, 0, 0);
    }
    editor->arrowDirY = 0;
    editor->arrowDirX = 0;
    StopSoundHandle_02005be0(&editor->arrowScrollSound, 0);
}

/* The down arrow: arrowDirY = 1. */
void StartScrollArrowYPositive(GraphicsEditor *editor, GraphicsWidget *button) {
    void *entry;

    entry = button;
    if (button->held == 0) {
        return;
    }
    PlaySoundEffect(&editor->soundEffects, 0x31);
    PlaySoundOnce(&editor->arrowScrollSound, 0xA7);
    if (entry != NULL) {
        entry = DynamicCast(entry, &gTypeInfoCDisplayObject, &gTypeInfoCSprite, -1);
    }
    if (entry != NULL) {
        SetEntryAnimation(entry, 0, 1);
    }
    editor->arrowDirY = 1;
}

/* The left arrow: arrowDirX = -1. */
void StartScrollArrowXNegative(GraphicsEditor *editor, GraphicsWidget *button) {
    void *entry;

    entry = button;
    if (button->held == 0) {
        return;
    }
    PlaySoundEffect(&editor->soundEffects, 0x31);
    PlaySoundOnce(&editor->arrowScrollSound, 0xA7);
    if (entry != NULL) {
        entry = DynamicCast(entry, &gTypeInfoCDisplayObject, &gTypeInfoCSprite, -1);
    }
    if (entry != NULL) {
        SetEntryAnimation(entry, 0, 1);
    }
    editor->arrowDirX = -1;
}

/* The right arrow: arrowDirX = 1. */
void StartScrollArrowXPositive(GraphicsEditor *editor, GraphicsWidget *button) {
    void *entry;

    entry = button;
    if (button->held == 0) {
        return;
    }
    PlaySoundEffect(&editor->soundEffects, 0x31);
    PlaySoundOnce(&editor->arrowScrollSound, 0xA7);
    if (entry != NULL) {
        entry = DynamicCast(entry, &gTypeInfoCDisplayObject, &gTypeInfoCSprite, -1);
    }
    if (entry != NULL) {
        SetEntryAnimation(entry, 0, 1);
    }
    editor->arrowDirX = 1;
}
