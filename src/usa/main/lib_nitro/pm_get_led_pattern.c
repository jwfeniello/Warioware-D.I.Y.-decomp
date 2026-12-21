#include "wwdiy/nitro_libs.h"

extern u32 PM_SendUtilityCommand(u32 request, u32 parameter, u16 *reply);

#define PM_REQUEST_READ_REGISTER 15
#define PM_REGISTER_LED_PATTERN 6

/* Asks how the power light blinks; 0 is success. */
u32 PM_GetLEDPattern(u32 *pattern) {
    u16 value;
    u32 result = PM_SendUtilityCommand(PM_REQUEST_READ_REGISTER, PM_REGISTER_LED_PATTERN, &value);

    if (result != 0) {
        return result;
    }
    if (pattern != NULL) {
        *pattern = value;
    }
    return result;
}
