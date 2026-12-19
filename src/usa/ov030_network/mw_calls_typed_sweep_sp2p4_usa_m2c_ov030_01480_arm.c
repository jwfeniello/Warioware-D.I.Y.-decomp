/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_FNTlDeleteBgLcd ov030_0224312c_usa_m2c_sweep_sp2p4_natural
#define EnableIrqMask target_0209281c
#define HaltForever target_02094ec0
#define DWCi_FNTlDeleteBg target_022430c8
#define DisableIrqMask target_0209284c
#define FX_ModS32 target_0208f824
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 EnableIrqMask();
 HaltForever();
 DWCi_FNTlDeleteBg();
extern void *target_022557e0;
extern void *target_022557e4;
s32 DisableIrqMask();
u8 FX_ModS32();

void ov030_022428b0_usa_m2c_sweep_sp2p4_natural(void *arg0, void *arg1) {
    s32 temp_r6;
    u8 temp_r0;

    temp_r6 = DisableIrqMask(1);
    temp_r0 = FX_ModS32(M2C_FIELD(arg0, u8 *, 3) + 1, M2C_FIELD(arg0, u16 *, 0));
    if (temp_r0 == M2C_FIELD(arg0, u8 *, 2)) {
        HaltForever();
    }
    M2C_FIELD((arg0 + (M2C_FIELD(arg0, u8 *, 3) * 4)), void **, 4) = arg1;
    M2C_FIELD(arg0, u8 *, 3) = temp_r0;
    EnableIrqMask(temp_r6);
}

u8 ov030_022429bc_usa_m2c_sweep_sp2p4_natural(s32 arg0) {
    void *var_r0;

    if (arg0 == 1) {
        var_r0 = target_022557e0;
    } else {
        var_r0 = target_022557e0 + 0xC;
    }
    return M2C_FIELD(var_r0, u8 *, 9);
}

void DWCi_FNTlDeleteBgLcd(s32 arg0) {
    DWCi_FNTlDeleteBg((void *) ((0x30 * arg0) + (s32) (target_022557e4 + 0x610)));
}

