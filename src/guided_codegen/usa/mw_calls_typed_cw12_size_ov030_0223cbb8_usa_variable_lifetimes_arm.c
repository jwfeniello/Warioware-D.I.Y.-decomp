/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MemFill32_0209561c target_0209561c
#define MemCopyAsm target_020956d8
#define SaveNetworkProfile target_0223cadc
#define DC_InvalidateRange target_02093df0
#define HaltForever target_02094ec0
#define Fill16 target_020954c8
#define WM_GetDispersionScanPeriod target_0209ebfc
#define CallWithZeroFlag3 target_0209ef90
#define memcmp target_020a8d1c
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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
 target_02092cbc();
 DC_InvalidateRange();
 HaltForever();
 Fill16();
 MemFill32_0209561c();
 MemCopyAsm();
 target_0209e85c();
 target_0209ec90();
 target_02214714();
 target_0223bd20();
 target_0223be68();
 target_0223be94();
 target_0223bfd4();
 target_0223c21c();
 target_0223c3ac();
 SaveNetworkProfile();
 target_0223ced8();
 target_0223d1e0();
 target_0223d204();
 target_02244004();
extern M2C_UNK target_0224ee44;
extern M2C_UNK target_0224ee48;
extern M2C_UNK target_0224ee94;
extern M2C_UNK target_02251738;
extern s32 target_0224ee50;
extern void *target_022557a0;
extern void *target_022557a4;
extern void *target_022557a8;
s16 WM_GetDispersionScanPeriod();
s32 CallWithZeroFlag3();
s32 memcmp();
s32 target_02243d7c();
s32 target_02243e04();
s32 target_02243e8c();
s8 target_022146d0();
u32 target_0223befc();
u32 target_0223bf88();
void target_0223c348();

void ov030_0223cbb8_usa_variable_lifetimes(void *arg0) {
    M2C_UNK var_r5;
    s32 temp_r0;
    void *var_r8;
    void *temp_r4;
    void *var_r7;
    s32 var_r6;

    temp_r4 = target_022557a8;
    MemFill32_0209561c(temp_r4 + 0x400, 0, 0xEF);
    MemCopyAsm(arg0, (s32) (temp_r4 + 0x440), 0x20);
    temp_r0 = VOL_FIELD(arg0, s32 *, 0x20);
    switch (temp_r0) {
    case 1:
        var_r5 = 5;
        VOL_FIELD(temp_r4, u8 *, 0x4E6) = (u8) ((VOL_FIELD(temp_r4, u8 *, 0x4E6) & ~3) | 1);
        break;
    case 2:
        var_r5 = 0xD;
        VOL_FIELD(temp_r4, u8 *, 0x4E6) = (u8) ((VOL_FIELD(temp_r4, u8 *, 0x4E6) & ~3) | 2);
        break;
    case 3:
        var_r5 = 0x10;
        VOL_FIELD(temp_r4, u8 *, 0x4E6) = (u8) ((VOL_FIELD(temp_r4, u8 *, 0x4E6) & ~3) | 3);
        break;
    default:
        var_r5 = 0;
        VOL_FIELD(temp_r4, u8 *, 0x4E6) = (u8) (VOL_FIELD(temp_r4, u8 *, 0x4E6) & ~3);
        break;
    }
    var_r8 = arg0 + 0x28;
    var_r7 = temp_r4 + 0x480;
    VOL_FIELD(temp_r4, u8 *, 0x4E6) = (u8) (VOL_FIELD(temp_r4, u8 *, 0x4E6) & ~0xFC);
    var_r6 = 0;
    do {
        MemCopyAsm(var_r8, (s32) var_r7, var_r5);
        var_r6 += 1;
        var_r7 += 0x10;
        var_r8 += 0x20;
    } while (var_r6 < 4);
    VOL_FIELD(temp_r4, s8 *, 0x4E7) = 2;
    MemFill32_0209561c(temp_r4 + 0x4F0, 0, 4);
    VOL_FIELD(temp_r4, s8 *, 0x4F5) = 1;
    VOL_FIELD(temp_r4, s8 *, 0x4F6) = 1;
    SaveNetworkProfile();
}
