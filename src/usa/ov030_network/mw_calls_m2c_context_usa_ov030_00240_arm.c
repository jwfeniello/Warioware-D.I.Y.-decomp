/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_GPErrorCallback ov030_02217e30_usa_context
#define dwc_main_DWCi_HandleGPError target_02217bc8
/* NAMES END */
#include "wwdiy/dwc_core.h"

void dwc_main_DWCi_HandleGPError();

typedef struct GpErrorNotice {
    s32 result;
    s32 errorCode;
} GpErrorNotice;

enum {                         /* GameSpy's codes for buddies */
    GP_ADDBUDDY_ALREADY_BUDDY = 0x603,
    GP_BM_NOT_BUDDY = 0x901,
    GP_DELBUDDY_NOT_BUDDY = 0xB01
};

/* An error of the GameSpy login server ends the connection, except the ones
 * about buddies that are or are not there. */
void DWCi_GPErrorCallback(void *connection, GpErrorNotice *notice) {
    s32 errorCode;

    errorCode = notice->errorCode;
    if ((errorCode != GP_ADDBUDDY_ALREADY_BUDDY) && (errorCode != GP_BM_NOT_BUDDY) && (errorCode != GP_DELBUDDY_NOT_BUDDY)) {
        dwc_main_DWCi_HandleGPError(3U);
    }
}
