/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressListUpArrow ov004_021e79f4_usa_m2c_consensus_sweep_sp2p4_byte
#define PressListDownArrow ov004_021e7ab0_usa_m2c_consensus_sweep_sp2p4_byte
#define PlaySoundEffect target_02005ba4
#define GetCompanyListTop target_021ea4b8
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/company.h"

extern u8 gCompanyRoom;
s16 GetCompanyListTop(void *, u8);
void PlaySoundEffect(void *, s32);
void MoveWidgetToAbsolutePositionAlt(void *, s16, s32, u16, u8);
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);

/* Sound played on base.sounds[0] for a list arrow. */
#define SOUND_ARROW 7
/* The low six bits of byte 0x1F of a sprite: non-zero plays the sound even
 * when the list cannot move (meaning unknown, probably a press count). */
#define SPRITE_BYTE_1F(sprite) (((u32) (((u8 *)(sprite))[0x1F] << 0x1A) >> 0x1A))

/* "Up" arrow of the list: shows the arrow pressed (barAnimation, 1); if
 * the room's top row (GetCompanyListTop) is not 0, starts
 * a scroll up (scrollState 2, widgets[0] to y 28) and plays the arrow
 * sound. */
void PressListUpArrow(CompanyScene *scene, MenuSprite *arrow) {
    ActivateButtonAndPlaySound(scene, arrow, scene->barAnimation, 1, 0);
    if (GetCompanyListTop(scene, gCompanyRoom) != 0) {
        scene->scrollState = 2;
        scene->scrollPending = 0;
        MoveWidgetToAbsolutePositionAlt(&scene->widgets[0], 0, 0x1C, 4U, 4U);
        PlaySoundEffect(scene->base.sounds[0], SOUND_ARROW);
        return;
    }
    if (SPRITE_BYTE_1F(arrow) == 0) {
        return;
    }
    PlaySoundEffect(scene->base.sounds[0], SOUND_ARROW);
}

/* "Down" arrow: the same, scrolling down (scrollState 1, widgets[0] to
 * y -36) unless the top row is already the last one (listLastTop). */
void PressListDownArrow(CompanyScene *scene, MenuSprite *arrow) {
    ActivateButtonAndPlaySound(scene, arrow, scene->barAnimation, 1, 0);
    if (scene->listLastTop != GetCompanyListTop(scene, gCompanyRoom)) {
        scene->scrollState = 1;
        scene->scrollPending = 0;
        MoveWidgetToAbsolutePositionAlt(&scene->widgets[0], 0, -0x24, 4U, 4U);
        PlaySoundEffect(scene->base.sounds[0], SOUND_ARROW);
        return;
    }
    if (SPRITE_BYTE_1F(arrow) == 0) {
        return;
    }
    PlaySoundEffect(scene->base.sounds[0], SOUND_ARROW);
}
