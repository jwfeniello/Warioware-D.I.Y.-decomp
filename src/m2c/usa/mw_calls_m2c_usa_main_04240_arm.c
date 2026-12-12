/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallWithZeroFlag3 main_0209ef90_usa_m2c
#define CallWithZeroFlag main_0209ee5c_usa_m2c
#define CallWithOneFlag main_0209f218_usa_m2c
#define ValidateWirelessParams main_0209f16c_usa_m2c
#define StartWirelessScanRequest target_0209ee6c
#define SendWirelessCommand04 target_0209efb8
#define SendWirelessCommand08 target_0209f1bc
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


 StartWirelessScanRequest();
 SendWirelessCommand04();
 SendWirelessCommand08();

void CallWithZeroFlag3(M2C_UNK arg0, M2C_UNK arg1, M2C_UNK arg2) {
    SendWirelessCommand04(arg0, arg1, arg2, 0U);
}

void CallWithZeroFlag(M2C_UNK arg0) {
    StartWirelessScanRequest(arg0, 0U);
}

void CallWithOneFlag(M2C_UNK arg0) {
    SendWirelessCommand08(arg0, (u16 *)1);
}

s32 ValidateWirelessParams(u16 *arg0) {
    u16 temp_r0;
    u16 temp_r1;

    if ((u32) M2C_FIELD(arg0, u16 *, 4) > 0x70U) {
        return 0;
    }
    temp_r1 = M2C_FIELD(arg0, u16 *, 0x18);
    if (((u32) temp_r1 < 0xAU) || ((u32) temp_r1 > 0x3E8U)) {
        return 0;
    }
    temp_r0 = M2C_FIELD(arg0, u16 *, 0x32);
    if (((u32) temp_r0 < 1U) || ((u32) temp_r0 > 0xEU)) {
        return 0;
    }
    return 1;
}

