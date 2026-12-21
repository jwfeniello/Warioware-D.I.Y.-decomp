typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"
#define NULL 0

extern s32 gTypeInfoCDisplayObject; /* RTTI descriptors for __dynamic_cast */
extern s32 gTypeInfoCSprite;
s32 __dynamic_cast(s32 *, void *, void *, s32);
void StopSoundPlayer(void *, s32);
void SetEntryAnimation(void *, s32, s32);

/* Release callback of the scroll arrows: sets the button, cast to a sprite
 * entry, back to animation 0, clears both arrow directions and stops the
 * arrow scroll sound. */
void ResetButtonAndStopSound(GraphicsEditor *editor, void *button) {
    void *entry;

    entry = button;
    if (entry != NULL) {
        entry = (void *) __dynamic_cast((s32 *) entry, &gTypeInfoCDisplayObject, &gTypeInfoCSprite, -1);
    }
    if (entry != NULL) {
        SetEntryAnimation(entry, 0, 0);
    }
    editor->arrowDirY = 0;
    editor->arrowDirX = 0;
    StopSoundPlayer(&editor->arrowScrollSound, 0);
}
