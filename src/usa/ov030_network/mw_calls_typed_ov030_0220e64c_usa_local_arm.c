/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WCM_EndSearchAsync target_020850ec
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

M2C_UNK target_0220ca8c();
s32 WCM_EndSearchAsync();

u8 ov030_0220e64c_usa_local(void *arg0, u8 arg1) {
    u8 temp_r2;
    u8 var_r1;
    u8 var_r4;

    var_r4 = arg1;
    if (var_r4 == 0x11) {
        return var_r4;
    }
    temp_r2 = M2C_FIELD(arg0, u8 *, 0xD12);
    var_r1 = 0;
    if ((u32) temp_r2 > (u32) var_r1) {
loop_3:
        if (M2C_FIELD((arg0 + (var_r1 * 4)), u8 *, 0x444) != 0) {
            var_r1 += 1;
            if ((u32) var_r1 < (u32) temp_r2) {
                goto loop_3;
            }
        }
    }
    if (var_r4 == 6) {
        if (temp_r2 == var_r1) {
            if (var_r1 == 0) {
                target_0220ca8c(5);
            } else {
                target_0220ca8c(6);
            }
            return 0x11U;
        }
        goto block_17;
    }
    if (temp_r2 == 0) {
        return var_r4;
    }
    if (temp_r2 == var_r1) {
        return var_r4;
    }
    if ((u32) M2C_FIELD((arg0 + (var_r1 * 4)), u8 *, 0x446) < 0x14U) {
        return var_r4;
    }
block_17:
    M2C_FIELD(arg0, u8 *, 0xD13) = var_r1;
    if (WCM_EndSearchAsync() != 1) {
        M2C_FIELD(arg0, u8 *, 0xD0E) = var_r4;
        var_r4 = 7;
    }
    return var_r4;
}

