/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WCM_GetApEssid target_02087204
#define DC_InvalidateRange target_02093df0
#define MI_CpuFill8 target_0209561c
#define DWCi_AC_GetPostalCode target_0220ed38
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern M2C_UNK target_02252720;
extern s32 WCM_GetApEssid();
extern s32 DC_InvalidateRange();
extern s32 MI_CpuFill8();
extern s32 target_0220cb6c();
extern s32 DWCi_AC_GetPostalCode();

void ov030_0220cac4_usa_cache_types(s32 arg0) {
    s32 temp_r0;
    s32 var_r1;
    s8 temp_r0_2;
    unsigned int var_r2;
    void *var_r2_2;

    var_r2 = M2C_FIELD(M2C_FIELD(&target_02252720, void **, 0xC), u8 *, 0x22);
    if (var_r2 == 0) {
        var_r2 = target_0220cb6c((u32) arg0);
    }
    M2C_FIELD(M2C_FIELD(&target_02252720, void **, 0xC), u8 *, 0x17) = var_r2;
    temp_r0 = WCM_GetApEssid(0);
    if (temp_r0 != 0) {
        DC_InvalidateRange(temp_r0, 0x20);
        DWCi_AC_GetPostalCode(temp_r0, M2C_FIELD(&target_02252720, void **, 0xC) + 0x18);
    }
    var_r1 = 0;
    var_r2_2 = M2C_FIELD(&target_02252720, void **, 0xC);
loop_5:
    temp_r0_2 = M2C_FIELD(var_r2_2, s8 *, 0x18);
    if (((s32) temp_r0_2 < 0x20) || ((s32) temp_r0_2 > 0x7E)) {
        MI_CpuFill8((u32) (M2C_FIELD(&target_02252720, void **, 0xC) + 0x18), 0, 0xAU);
        return;
    }
    var_r1 += 1;
    var_r2_2 += 1;
    if (var_r1 >= 0xA) {
        return;
    }
    goto loop_5;
}
