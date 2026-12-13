/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseListScrollHandle ov004_021e7c28_usa_m2c_stackargs_sweep_sp2p4_natural_o2p
#define PlaySoundEffect target_02005ba4
#define StopSoundHandle_02005be0 target_02005be0
#define ActivateButtonAndPlaySound target_02037bd4
#define SnapListScroll target_021e6478
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/company.h"

void PlaySoundEffect(void *, s32);
void StopSoundHandle_02005be0(void *, s32);
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);
void SnapListScroll(void *);

/* Sound played on base.sounds[0] when the scroll handle is let go. */
#define SOUND_RELEASE 0x2D
#define LIST_BAR_FIRST 1
#define LIST_BAR_LAST 10

/* Touch callback of the list's scroll handle (a second build of the same
 * function): once bit 6 of the sprite's flags21 is set (probably
 * "released"), the scroll bar sprites get barAnimation again, the list
 * snaps to a rest position, the release sound plays and sounds[1] stops. */
void ReleaseListScrollHandle(CompanyScene *scene, MenuSprite *handle) {
    /* The last argument goes through a local, as in the matched code. */
    s32 fifth;
    s32 i;

    if (((u32) (handle->flags21 << 0x19) >> 0x1F) == 0) {
        return;
    }
    scene->dragging = 0;
    i = LIST_BAR_FIRST;
    do {
        fifth = 0;
        ActivateButtonAndPlaySound(scene, &scene->listSprites[i], scene->barAnimation, 0, fifth);
        i += 1;
    } while (i <= LIST_BAR_LAST);
    SnapListScroll(scene);
    PlaySoundEffect(scene->base.sounds[0], SOUND_RELEASE);
    StopSoundHandle_02005be0(scene->base.sounds[1], 0);
}
