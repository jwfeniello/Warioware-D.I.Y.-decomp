/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateFrameAnimationControls ov017_021f3944_usa_native_null
#define gSaveManagerHigh target_021cad24
#define GetObjectArtFrameCount target_02031458
#define gGraphicsEditObject target_021a2bcc
#define gGraphicsEditAnimation target_021a2c8c
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
/* NAMES END */
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

class CallbackOwner;
typedef void (CallbackOwner::*Callback)();
extern "C" GraphicsAppState gSaveManagerHigh;
extern "C" s32 GetObjectArtFrameCount(u8 *, s32, s32);
extern "C" s32 gGraphicsEditObject; /* object being edited */
extern "C" s32 gGraphicsEditAnimation; /* animation being edited */
extern "C" void SetSpriteAnimationIndex(void *, s16);
extern "C" void SetControlVisibility(void *, s32);
extern "C" void SetEntryAnimation(void *, s32, s32);

#define PLAYBACK_BUTTON 8     /* frameWidgets[8]: shows animationPlaying */
#define PLAYBACK_DISABLED_ICON 0x178

/* For a one-frame animation: stops the playback (animationPlaying), shows
 * the four lists of playerFrames, clears the per-frame callback of playerList
 * and gives frameWidgets[8] icon 0x178. Otherwise sets frameWidgets[8] to
 * animation animationPlaying. */
extern "C" void UpdateFrameAnimationControls(GraphicsEditor *editor) {
    s32 i;

    if (GetObjectArtFrameCount(gSaveManagerHigh.game, gGraphicsEditObject, gGraphicsEditAnimation) <= 1) {
        i = 0;
        editor->animationPlaying = 0;
        do {
            SetControlVisibility(&editor->playerFrames[i], 1);
            i += 1;
        } while (i < 4);
        /* Stored as a null pointer to member: as a GraphicsCallback the two
         * words would be written differently. */
        *(Callback *)&editor->playerList.updateCallback = 0;
        SetSpriteAnimationIndex(editor->frameWidgets[PLAYBACK_BUTTON].image, PLAYBACK_DISABLED_ICON);
        return;
    }
    SetEntryAnimation(&editor->frameWidgets[PLAYBACK_BUTTON], editor->animationPlaying, 0);
}
