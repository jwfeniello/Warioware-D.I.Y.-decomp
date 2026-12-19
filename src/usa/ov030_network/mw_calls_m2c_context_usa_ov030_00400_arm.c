/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_HandleSBError ov030_02220ff4_usa_context
#define dwc_match_DWCi_HandleGPError ov030_02220f80_usa_context
#define DWCi_StopMatching target_0221bebc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

 DWCi_StopMatching();

u32 DWCi_HandleSBError(u32 arg0, s32 arg1, s32 arg2) {
    s32 var_r2;
    u32 temp_r4;
    u32 var_r0;

    var_r0 = arg0;
    var_r2 = arg2;
    temp_r4 = var_r0;
    if (temp_r4 == 0) {
        return 0U;
    }
    switch (temp_r4) {
    default:
        break;
    case 1:
        var_r0 = 6;
        var_r2 = -0x32;
        break;
    case 2:
        var_r0 = 6;
        var_r2 = -0x1E;
        break;
    case 3:
        var_r0 = 6;
        var_r2 = -0x14;
        break;
    case 4:
        var_r0 = 6;
        var_r2 = -0x28;
        break;
    case 5:
        var_r0 = 9;
        var_r2 = -1;
        break;
    case 6:
        var_r0 = 9;
        var_r2 = -2;
        break;
    }
    DWCi_StopMatching((s32) var_r0, var_r2 + 0xFFFEB3F8);
    return temp_r4;
}

u32 dwc_match_DWCi_HandleGPError(u32 arg0, s32 arg1, s32 arg2) {
    s32 var_r2;
    u32 temp_r4;
    u32 var_r0;

    var_r0 = arg0;
    var_r2 = arg2;
    temp_r4 = var_r0;
    if (temp_r4 == 0) {
        return 0U;
    }
    switch (temp_r4) {
    default:
        break;
    case 1:
        var_r0 = 9;
        var_r2 = -1;
        break;
    case 2:
        var_r0 = 9;
        var_r2 = -2;
        break;
    case 3:
        var_r0 = 6;
        var_r2 = -0xA;
        break;
    case 4:
        var_r0 = 6;
        var_r2 = -0x14;
        break;
    }
    DWCi_StopMatching((s32) var_r0, var_r2 + 0xFFFEC398);
    return temp_r4;
}

