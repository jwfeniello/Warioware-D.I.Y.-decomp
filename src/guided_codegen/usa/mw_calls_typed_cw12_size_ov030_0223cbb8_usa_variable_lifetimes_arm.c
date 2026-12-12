/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MemFill32_0209561c target_0209561c
#define MemCopyAsm target_020956d8
#define SaveNetworkProfile target_0223cadc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))

 MemFill32_0209561c();
 MemCopyAsm();
 SaveNetworkProfile();
extern void *target_022557a8;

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
