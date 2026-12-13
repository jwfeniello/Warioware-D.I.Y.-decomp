/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallWithStoredByte_021e7b54 ov004_021e7b54_usa_context
#define CallWithStoredByte_021e7a94 ov004_021e7a94_usa_context
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
typedef int s32;
#include "wwdiy/company.h"

/* Declared without parameters, as the matched code was built. */
void ActivateButtonAndPlaySound();

/* Two identical sprite callbacks: show `sprite` with the list's scroll
 * bar animation (barAnimation). */
void CallWithStoredByte_021e7b54(CompanyScene *scene, MenuSprite *sprite) {
    ActivateButtonAndPlaySound((s32) scene, sprite, scene->barAnimation, 0, 0);
}

void CallWithStoredByte_021e7a94(CompanyScene *scene, MenuSprite *sprite) {
    ActivateButtonAndPlaySound((s32) scene, sprite, scene->barAnimation, 0, 0);
}
