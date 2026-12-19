/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCUtilAddressSettings_SetAutoAddress ov030_02235cf4_usa_m2c_sweep_sp2p4_natural
#define DWCUtilAddressSettings_IsItemEnabled ov030_02236704_usa_m2c_sweep_sp2p4_natural
#define scenesetlist_taskPushCount ov030_02237640_usa_m2c_sweep_sp2p4_natural
#define DWCUtilAddressSettings_DrawRows target_02236354
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 DWCUtilAddressSettings_DrawRows();
 target_0223c5d8();
 target_0223c5ec();
 target_0223c600();
extern M2C_UNK target_0225574c;

void DWCUtilAddressSettings_SetAutoAddress(s32 arg0) {
    s8 var_r5;
    void *temp_r0;

    temp_r0 = target_0223c5d8();
    if (M2C_FIELD(temp_r0, u8 *, 0xF5) == arg0) {
        return;
    }
    if (arg0 != 0) {
        if (M2C_FIELD(M2C_FIELD(&target_0225574c, void **, 8), u8 *, 0x43) != 0) {
            var_r5 = 1;
        } else {
            var_r5 = 0;
        }
    } else {
        var_r5 = 0;
        M2C_FIELD(M2C_FIELD(&target_0225574c, void **, 8), u8 *, 0x43) = (u8) M2C_FIELD(temp_r0, u8 *, 0xF6);
    }
    target_0223c5ec(arg0);
    target_0223c600(var_r5);
    DWCUtilAddressSettings_DrawRows();
}

s32 DWCUtilAddressSettings_IsItemEnabled(u32 arg0) {
    s32 var_r1;
    void *temp_r0;

    temp_r0 = target_0223c5d8();
    var_r1 = 1;
    switch (arg0) {
    default:
        break;
    case 7:
        if (M2C_FIELD(temp_r0, u8 *, 0xF5) == 0) {
            var_r1 = 0;
        }
        break;
    case 0:
    case 1:
        if ((u32) (u8) (M2C_FIELD(temp_r0, u8 *, 0xE7) + 0xFF) <= 1U) {
            var_r1 = 0;
        }
        break;
    case 4:
    case 5:
    case 6:
        if (M2C_FIELD(temp_r0, u8 *, 0xF5) != 0) {
            var_r1 = 0;
        }
        break;
    case 9:
    case 10:
        if (M2C_FIELD(temp_r0, u8 *, 0xF6) != 0) {
            var_r1 = 0;
        }
        break;
    }
    return var_r1;
}

void scenesetlist_taskPushCount(void) {
    s32 var_r4;
    u8 temp_r0;
    void *temp_r1;

    var_r4 = 0;
    do {
        temp_r1 = M2C_FIELD(&target_0225574c, s32 *, 8) + var_r4;
        temp_r0 = M2C_FIELD(temp_r1, u8 *, 4);
        if (temp_r0 != 0) {
            M2C_FIELD(temp_r1, u8 *, 4) = (u8) (temp_r0 - 1);
            if (M2C_FIELD((M2C_FIELD(&target_0225574c, s32 *, 8) + var_r4), u8 *, 4) == 0) {
                DWCUtilAddressSettings_DrawRows();
            }
        }
        var_r4 += 1;
    } while (var_r4 < 4);
}

