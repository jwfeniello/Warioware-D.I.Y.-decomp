/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallWithStoredByte_021e7b54 ov004_021e7b54_usa_context
#define CallWithStoredByte_021e7a94 ov004_021e7a94_usa_context
#define ShowButtonStateAndPlaySound target_02037bd4
/* NAMES END */
typedef int s32;
#include "wwdiy/company.h"

/* Declared without parameters, as the matched code was built. */
void ShowButtonStateAndPlaySound();

/* Two identical sprite callbacks: show `sprite` with the list's scroll
 * bar animation (barAnimation). */
void CallWithStoredByte_021e7b54(CompanyScene *scene, MenuSprite *sprite) {
    ShowButtonStateAndPlaySound((s32) scene, sprite, scene->barAnimation, 0, 0);
}

/* The second copy. */
void CallWithStoredByte_021e7a94(CompanyScene *scene, MenuSprite *sprite) {
    ShowButtonStateAndPlaySound((s32) scene, sprite, scene->barAnimation, 0, 0);
}
