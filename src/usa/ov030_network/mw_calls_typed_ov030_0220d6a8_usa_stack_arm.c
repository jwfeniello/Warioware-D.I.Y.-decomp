/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MemCopyAsm target_020956d8
#define DWCi_AC_GetNintendoShopWepKey target_0220ed10
#define DWCi_AC_GetNintendoUSBWepKey target_0220eda8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

M2C_UNK MemCopyAsm();
M2C_UNK DWCi_AC_GetNintendoShopWepKey();
M2C_UNK DWCi_AC_GetNintendoUSBWepKey();

s32 ov030_0220d6a8_usa_stack(void *arg0, u32 arg1, u8 *arg2) {
    void *var_r0;

    var_r0 = arg0;
    switch (arg1) {
    case 2:
        var_r0 += 0x100;
        
    case 1:
        var_r0 += 0x100;
        
    case 0:
        *arg2 = (u8) ((u32) (M2C_FIELD(var_r0, u8 *, 0xE6) << 0x1E) >> 0x1E);
        MemCopyAsm(var_r0 + 0x80, arg2 + 2, 0x10);
        break;
    case 5:
        var_r0 += 0x100;
        
    case 4:
        var_r0 += 0x100;
        
    case 3:
        *arg2 = 1;
        MemCopyAsm(var_r0 + 0xD1, arg2 + 2, 5);
        break;
    case 6:
        *arg2 = 2;
        DWCi_AC_GetNintendoUSBWepKey((M2C_FIELD(var_r0, u8 *, 0xD13) * 0xC0) + (s32) (var_r0 + 0x47C), arg2 + 2);
        break;
    case 7:
        *arg2 = 2;
        DWCi_AC_GetNintendoShopWepKey((M2C_FIELD(var_r0, u8 *, 0xD13) * 0xC0) + (s32) (var_r0 + 0x47C), arg2 + 2);
        break;
    case 8:
    case 9:
        break;
    }
    if (*arg2 != 0) {
        return 1;
    }
    return 0;
}

