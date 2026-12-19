/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PM_GetBackLight main_0209bc84_usa_loadtypes
#define PM_SendUtilityCommand target_0209b9ac
/* NAMES END */
#include "wwdiy/nitro_libs.h"

extern u32 PM_SendUtilityCommand(u32 request, u32 parameter, u16 *reply);

#define PM_REQUEST_READ_REGISTER 15
#define PM_REGISTER_CONTROL 1
#define PM_CONTROL_LOWER_LIGHT 4
#define PM_CONTROL_UPPER_LIGHT 8

/* Asks which of the two screens is lit; 0 is success. */
u32 PM_GetBackLight(BOOL *upper, BOOL *lower) {
    u16 control;
    u32 result = PM_SendUtilityCommand(PM_REQUEST_READ_REGISTER, PM_REGISTER_CONTROL, &control);

    if (result == 0) {
        if (upper != NULL) {
            *upper = (control & PM_CONTROL_UPPER_LIGHT) != 0;
        }
        if (lower != NULL) {
            *lower = (control & PM_CONTROL_LOWER_LIGHT) != 0;
        }
    }
    return result;
}
