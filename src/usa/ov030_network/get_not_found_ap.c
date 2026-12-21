#include "wwdiy/dwc_core.h"

/* Error -51099 if the search heard an access point, -50099 if it heard none. */
s32 GetNotFoundAP(AcControl *control) {
    if (control->foundAny == 0) {
        return -50099;
    }
    return -51099;
}
