/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetNotFoundAP ov030_0220d9b4_usa_m2c
/* NAMES END */
#include "wwdiy/dwc_core.h"

/* Error -51099 if the search heard an access point, -50099 if it heard none. */
s32 GetNotFoundAP(AcControl *control) {
    if (control->foundAny == 0) {
        return -50099;
    }
    return -51099;
}
