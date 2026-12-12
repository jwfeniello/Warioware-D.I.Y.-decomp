/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TailCall_0209fee0 main_020a0828_usa_m2c
#define SetChannelValueAndUpdate main_020a0ce4_usa_m2c
#define SendWirelessCommand19 main_020a09dc_usa_m2c
#define CopyOrClearMemoryRange main_020a23d8_usa_m2c
#define SendParam0D main_020a1ec8_usa_m2c
#define IsValidChannel main_020a1eac_usa_m2c
#define MemFill32_0209561c target_0209561c
#define MemCopyAsm target_020956d8
#define WMi_SetCallbackTable target_0209e060
#define WMi_SendCommand target_0209e0d0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))


 MemFill32_0209561c();
 MemCopyAsm();
 WMi_SetCallbackTable();
 target_0209fee0();
 target_020a0d30();
extern s32 *target_021dd62c;
s32 WMi_SendCommand();
s32 target_0209e218();
s32 target_020a1eac();

void TailCall_0209fee0(void) {
    target_0209fee0();
}

void SetChannelValueAndUpdate(u16 arg0, s32 arg1, u16 *arg2) {
    if (target_020a1eac() != 0) {
        M2C_FIELD(&target_021dd62c[arg0 - 1], s32 *, 0x14E8) = arg1;
    }
    target_020a0d30(arg0, arg1, arg2);
}

s32 SendWirelessCommand19(M2C_UNK arg0, u32 arg1) {
    s32 temp_r0;
    s32 var_r0;

    temp_r0 = target_0209e218();
    if (temp_r0 != 0) {
        return temp_r0;
    }
    if ((arg1 != 0) && (arg1 != 1)) {
        return 6;
    }
    WMi_SetCallbackTable(0x19, arg0);
    var_r0 = WMi_SendCommand(0x19, 1, arg1);
    if (var_r0 == 0) {
        var_r0 = 2;
    }
    return var_r0;
}

void CopyOrClearMemoryRange(u32 *arg0, u32 arg1, u32 arg2, s32 arg3) {
    u32 temp_ip;
    u32 temp_r1;
    u32 var_lr;
    u32 var_r2;

    var_r2 = arg2;
    var_lr = arg1;
    temp_ip = M2C_FIELD(arg0, u32 *, 0);
    if (var_lr < 0x4000U) {
        var_lr = 0x4000;
    }
    if (var_r2 > 0x8000U) {
        var_r2 = 0x8000;
    }
    temp_r1 = temp_ip + M2C_FIELD(arg0, s32 *, 0xC);
    if (var_lr < temp_ip) {
        var_lr = temp_ip;
    }
    if (var_r2 > temp_r1) {
        var_r2 = temp_r1;
    }
    if (var_lr >= var_r2) {
        return;
    }
    if (arg3 != 0) {
        MemFill32_0209561c(M2C_FIELD(arg0, s32 *, 8) + var_lr, 0, var_r2 - var_lr);
        return;
    }
    MemCopyAsm(M2C_FIELD(arg0, s32 *, 4) + var_lr, M2C_FIELD(arg0, s32 *, 8) + var_lr, var_r2 - var_lr);
}

void SendParam0D(u16 arg0, u16 arg1) {
    u16 sp0;

    sp0 = arg1;
    target_020a0d30(arg0, 0xD, &sp0);
}

s32 IsValidChannel(u32 arg0) {
    if ((arg0 >= 1U) && (arg0 <= 0xFU)) {
        return 1;
    }
    return 0;
}

