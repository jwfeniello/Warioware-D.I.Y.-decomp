/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWC_AC_GetApSpotInfo ov030_0220c614_usa_m2c_sweep_sp2p4_natural
#define DWCi_AC_GetMemPtr target_0220c9b8
#define MemCopyAsm target_020956d8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 MemCopyAsm();
 DWCi_AC_GetMemPtr();
extern M2C_UNK target_02252720;
u32 target_0220ca70();
u8 target_0220cb6c();

s32 DWC_AC_GetApSpotInfo(void *arg0) {
    s32 var_r4;
    u32 temp_r0;
    u8 temp_r0_2;

    var_r4 = 0;
    temp_r0 = target_0220ca70();
    if ((temp_r0 >= 0xAU) && (temp_r0 <= 0x10U)) {
        temp_r0_2 = M2C_FIELD(M2C_FIELD(&target_02252720, void **, 0xC), u8 *, 0x17);
        if ((temp_r0_2 != 4) && (temp_r0_2 != 8)) {

        } else {
            MemCopyAsm(M2C_FIELD(&target_02252720, void **, 0xC) + 0x18, arg0, 0xA);
            var_r4 = 1;
        }
    }
    return var_r4;
}

void ov030_0220ca10_usa_m2c_sweep_sp2p4_natural(u8 arg0) {
    void *temp_r4;
    void *temp_r5;

    temp_r5 = DWCi_AC_GetMemPtr(1);
    temp_r4 = DWCi_AC_GetMemPtr(0x10);
    M2C_FIELD(temp_r5, u8 *, 9) = arg0;
    if ((u32) arg0 >= 0x10U) {
        return;
    }
    if ((u32) arg0 > (u32) M2C_FIELD(temp_r5, u8 *, 0x16)) {
        M2C_FIELD(temp_r5, u8 *, 0x16) = arg0;
        if ((u32) arg0 > 7U) {
            M2C_FIELD(temp_r5, u8 *, 0x15) = target_0220cb6c(M2C_FIELD(temp_r4, u8 *, 0xD0D));
            M2C_FIELD(temp_r5, u8 *, 0x14) = (u8) M2C_FIELD((temp_r4 + (M2C_FIELD(temp_r4, u8 *, 0xD13) * 4)), u8 *, 0x444);
        }
    }
}

