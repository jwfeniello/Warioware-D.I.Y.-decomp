/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetButtonAndStopSound ov017_021eb6fc_usa_m2c_consensus_access_sweep_sp2p4_calls
#define DynamicCast target_020b6384
#define gTypeInfoCDisplayObject target_020c0544
#define gTypeInfoCSprite target_020c0588
#define StopSoundHandle_02005be0 target_02005be0
#define SetEntryAnimation target_02011960
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"
#define NULL 0

extern s32 gTypeInfoCDisplayObject; /* RTTI descriptors for DynamicCast */
extern s32 gTypeInfoCSprite;
s32 DynamicCast();
void StopSoundHandle_02005be0();
void SetEntryAnimation();

/* Release callback of the scroll arrows: sets the button, cast to a sprite
 * entry, back to animation 0, clears both arrow directions and stops the
 * arrow scroll sound. */
void ResetButtonAndStopSound(GraphicsEditor *editor, void *button) {
    void *entry;

    entry = button;
    if (entry != NULL) {
        entry = (void *) DynamicCast((s32 *) entry, &gTypeInfoCDisplayObject, &gTypeInfoCSprite, -1);
    }
    if (entry != NULL) {
        SetEntryAnimation(entry, 0, 0);
    }
    editor->arrowDirY = 0;
    editor->arrowDirX = 0;
    StopSoundHandle_02005be0(&editor->arrowScrollSound, 0);
}
