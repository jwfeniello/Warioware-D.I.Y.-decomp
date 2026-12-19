/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_GdbRequestResultToAsyncResult ov030_0224b974_usa_m2c_consensus_composed
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

u32 DWCi_GdbRequestResultToAsyncResult(u32 arg0, s32 *arg1) {
    *arg1 = 0x14;
    switch (arg0) {
    case 0:
        *arg1 = 0;
        return 1U;
    case 1:
        return 2U;
    case 2:
        return 3U;
    case 3:
        return 4U;
    case 4:
        return 5U;
    case 5:
        return 6U;
    case 6:
        *arg1 = 9;
        return 7U;
    case 7:
        return 8U;
    case 8:
        return 9U;
    case 9:
        return 0xAU;
    case 10:
        return 0xBU;
    case 11:
        return 0xCU;
    case 12:
        return 0xDU;
    case 13:
        return 0xEU;
    case 14:
        return 0xFU;
    case 15:
        return 0x10U;
    case 16:
        return 0x11U;
    case 17:
        return 0x12U;
    case 18:
        return 0x13U;
    case 19:
        return 0x14U;
    case 20:
        return 0x15U;
    case 21:
        return 0x1EU;
    case 22:
        return 0x16U;
    default:
        return 0x16U;
    }
}

