typedef signed char s8;
typedef unsigned char u8;
#include "wwdiy/company.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_system.h"

/* Declared without parameters, as the matched code was built. */
extern s8 target_021a2b72;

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
