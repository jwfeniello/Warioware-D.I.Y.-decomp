#include "wwdiy/dwc_util.h"

void sceneseteditaddress_endScene3(void);
void sceneseteditaddress_procWin(void);
void sceneseteditaddress_procError(void);

/* Once the number pad is gone: leaves, says that the address is not valid,
 * or asks whether it is correct. */
void sceneseteditaddress_endScene2(void) {
    u8 result;

    if (DWCi_KB10lIsInit()) {
        return;
    }
    result = gDwcUtilAddressEntry->result;
    if (result == 0) {
        DWCi_ChangeScene(sceneseteditaddress_endScene3);
        return;
    }
    if (result == 2) {
        /* "These settings are invalid. Confirm the information and try again. ..." */
        DWCi_WINlInitEx(6, 3, 1, -1, 0);
        DWCi_ChangeScene(sceneseteditaddress_procError);
        return;
    }
    /* "Are these settings correct?" */
    DWCi_WINlInitEx(71, 2, 1, -1, 0);
    DWCi_ChangeScene(sceneseteditaddress_procWin);
}
