/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateTechniqueButtons ov004_021e57ac_usa_arithmetic
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/company.h"

/* Declared without parameters, as the matched code was built. */
s32 ActivateButtonAndPlaySound();

/* Animations of the technique buttons and their marks. */
#define BUTTON_LOCKED 9
#define BUTTON_DONE 8
#define BUTTON_NEW 4               /* + technique / 8: one colour per group of eight */
#define MARK_LOCKED 0x20
#define MARK_NONE 0

/* Sets the dojo's 32 technique buttons from techniqueStates: 0 locked
 * (button 9, mark 0x20), 1 new (4 + group), 2 open (group), 3 complete
 * (8); the groups are of eight techniques. */
void UpdateTechniqueButtons(CompanyScene *scene) {
    s32 i;
    u32 state;

    i = 0;
    do {
        state = scene->techniqueStates[i];
        switch (state) {
        default:
            break;
        case 0:
            ActivateButtonAndPlaySound(scene, &scene->dojoSprites[i], 0, BUTTON_LOCKED, 0);
            ActivateButtonAndPlaySound(scene, &scene->dojoSprites[i + COMPANY_DOJO_MARK], 0, MARK_LOCKED, 0);
            break;
        case 1:
            ActivateButtonAndPlaySound(scene, &scene->dojoSprites[i], 0, i / 8 + BUTTON_NEW, 0);
            ActivateButtonAndPlaySound(scene, &scene->dojoSprites[i + COMPANY_DOJO_MARK], 0, MARK_NONE, 0);
            break;
        case 2:
            ActivateButtonAndPlaySound(scene, &scene->dojoSprites[i], 0, i / 8, 0);
            ActivateButtonAndPlaySound(scene, &scene->dojoSprites[i + COMPANY_DOJO_MARK], 0, MARK_NONE, 0);
            break;
        case 3:
            ActivateButtonAndPlaySound(scene, &scene->dojoSprites[i], 0, BUTTON_DONE, 0);
            ActivateButtonAndPlaySound(scene, &scene->dojoSprites[i + COMPANY_DOJO_MARK], 0, MARK_NONE, 0);
            break;
        }
        i += 1;
    } while (i < COMPANY_TECHNIQUES);
}
