typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"
#define NULL 0

void PlaySoundOnce();
void SetEntryAnimation();
extern u8 gTypeInfoCDisplayObject[]; /* RTTI descriptors for __dynamic_cast */
extern u8 gTypeInfoCSprite[];
u32 PlaySoundEffect();
void * __dynamic_cast();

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
        entry = __dynamic_cast(entry, gTypeInfoCDisplayObject, gTypeInfoCSprite, -1);
    }
    if (entry != NULL) {
        SetEntryAnimation(entry, 0, 1);
    }
    editor->arrowDirY = -1;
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
        entry = __dynamic_cast(entry, gTypeInfoCDisplayObject, gTypeInfoCSprite, -1);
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
        entry = __dynamic_cast(entry, gTypeInfoCDisplayObject, gTypeInfoCSprite, -1);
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
        entry = __dynamic_cast(entry, gTypeInfoCDisplayObject, gTypeInfoCSprite, -1);
    }
    if (entry != NULL) {
        SetEntryAnimation(entry, 0, 1);
    }
    editor->arrowDirX = 1;
}
