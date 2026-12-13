/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LeaveCompanyScene ov004_021e85d8_usa_m2c
#define ReturnToPreviousScene target_020022b0
/* NAMES END */
typedef signed char s8;
typedef unsigned char u8;
#include "wwdiy/company.h"

/* Declared without parameters, as the matched code was built. */
void ReturnToPreviousScene();
extern s8 target_021a2b72;
extern u8 gCompanyRoom;

/* Leaves the company scene: clears data_021a2b72, turns the problem and
 * hint rooms into the result room for the next visit, and tells the scene
 * manager (ReturnToPreviousScene). */
void LeaveCompanyScene(CompanyScene *scene) {
    target_021a2b72 = 0;
    if ((gCompanyRoom != COMPANY_ROOM_PROBLEM) && (gCompanyRoom != COMPANY_ROOM_HINT)) {

    } else {
        gCompanyRoom = COMPANY_ROOM_RESULT;
    }
    ReturnToPreviousScene(scene->base.manager);
}
