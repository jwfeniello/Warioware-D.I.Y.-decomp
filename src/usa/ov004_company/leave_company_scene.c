typedef signed char s8;
typedef unsigned char u8;
#include "wwdiy/company.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_system.h"

/* Declared without parameters, as the matched code was built. */
extern s8 gCompanyEntryMode;

/* Leaves the company scene: clears gCompanyEntryMode, turns the problem and
 * hint rooms into the result room for the next visit, and tells the scene
 * manager (ReturnToPreviousScene). */
void LeaveCompanyScene(CompanyScene *scene) {
    gCompanyEntryMode = COMPANY_ENTRY_MENU;
    if ((gCompanyRoom != COMPANY_ROOM_PROBLEM) && (gCompanyRoom != COMPANY_ROOM_HINT)) {

    } else {
        gCompanyRoom = COMPANY_ROOM_RESULT;
    }
    ReturnToPreviousScene(scene->base.manager);
}
