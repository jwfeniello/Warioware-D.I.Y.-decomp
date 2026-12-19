/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseListScrollHandle ov004_021e7c28_usa_m2c_sweep_sp2p4_natural_o2p
#define SnapListScroll target_021e6478
#define ShowButtonStateAndPlaySound target_02037bd4
#define PlaySoundEffect target_02005ba4
#define StopSoundHandle_02005be0 target_02005be0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/company.h"

/* Declared without parameters, as the matched code was built. */
s32 ShowButtonStateAndPlaySound();
s32 SnapListScroll();
u32 PlaySoundEffect();
u32 StopSoundHandle_02005be0();

/* Sound played on base.sounds[0] when the scroll handle is let go. */
#define SOUND_RELEASE 0x2D
#define LIST_BAR_FIRST 1
#define LIST_BAR_LAST 10

/* Touch callback of the list's scroll handle: once bit 6 of the sprite's
 * flags21 is set (probably "released"), the drag ends: the scroll bar
 * sprites get barAnimation again, the list snaps to a rest position
 * (SnapListScroll), the release sound plays and sounds[1] stops.
 * Returns the stop's result, or 0 while still held. */
u32 ReleaseListScrollHandle(CompanyScene *scene, MenuSprite *handle) {
    s32 i;
    u32 released;

    released = (u32) (handle->flags21 << 0x19) >> 0x1F;
    if (released == 0) {
        return released;
    }
    scene->dragging = 0;
    i = LIST_BAR_FIRST;
    do {
        ShowButtonStateAndPlaySound(scene, &scene->listSprites[i], scene->barAnimation, 0, 0);
        i += 1;
    } while (i <= LIST_BAR_LAST);
    SnapListScroll(scene);
    PlaySoundEffect(scene->base.sounds[0], SOUND_RELEASE);
    return StopSoundHandle_02005be0(scene->base.sounds[1], 0);
}
