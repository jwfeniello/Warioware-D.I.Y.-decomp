/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UtilAcWcm_GetApList ov030_02226020_usa_refined
#define WCM_LockApList target_02086d08
#define Copy32 target_02095540
#define WCM_CountApList target_02086cb0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef s32 M2C_UNK;

M2C_UNK WCM_LockApList();
M2C_UNK Copy32();
s32 * target_02086d84();
s32 WCM_CountApList();

s32 UtilAcWcm_GetApList(s32 *arg0, s32 arg1) {
    s32 var_r5 = arg0;
    s32 temp_r0;
    s32 var_r4;

    WCM_LockApList(1);
    temp_r0 = WCM_CountApList();
    if (temp_r0 > 0) {
        var_r4 = 0;
        if (temp_r0 > 0) {
loop_2:
            if (var_r4 < arg1) {
                Copy32(target_02086d84((u16) var_r4), var_r5, 0xC0);
                var_r4 += 1;
                var_r5 += 0xC0;
                if (var_r4 < temp_r0) {
                    goto loop_2;
                }
            }
        }
    }
    WCM_LockApList(0);
    return temp_r0;
}

