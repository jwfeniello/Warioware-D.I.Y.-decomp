/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_GdbRequestResultToAsyncResult ov030_0224b974_usa_m2c_consensus_control_sweep_sp2p4_default_last_2
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* Sake's result of a request as GDB_RESULT_*, and the DWC error it is
 * reported as: nearly all are one higher, 6 is a lack of memory. */
int DWCi_GdbRequestResultToAsyncResult(int sakeResult, int *dwcError)
{
    *dwcError = GDB_DWC_GDB;
    switch ((u32)sakeResult) {
    case 0:
        *dwcError = GDB_DWC_NONE;
        return GDB_RESULT_SUCCESS;
    case 1:
        return 2;
    case 2:
        return 3;
    case 3:
        return 4;
    case 4:
        return 5;
    case 5:
        return 6;
    case 6:
        *dwcError = GDB_DWC_MEMORY;
        return 7;
    case 7:
        return 8;
    case 8:
        return 9;
    case 9:
        return 10;
    case 10:
        return 11;
    case 11:
        return 12;
    case 12:
        return 13;
    case 13:
        return 14;
    case 14:
        return 15;
    case 15:
        return 16;
    case 16:
        return 17;
    case 17:
        return 18;
    case 18:
        return 19;
    case 19:
        return 20;
    case 20:
        return 21;
    case 21:
        return 30;
    case 22:
        return GDB_RESULT_UNKNOWN;
    default:
        return GDB_RESULT_UNKNOWN;
    }
}
