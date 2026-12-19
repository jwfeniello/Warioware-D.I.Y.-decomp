/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SendWmCommand12 target_0209c270
#define KeepVersionText target_02000b98
#define gsiMemoryCallbacksSet target_020511e0
#define DWCi_AUTH_MakeWiFiID target_0221573c
#define DWC_Acc_CheckFriendKey target_022450a8
#define DWCi_GsMalloc target_02215cc8
#define DWCi_GsRealloc target_02215cdc
#define DWCi_GsFree target_02215cf8
#define DWCi_GsMemalign target_02215d10
#define ReadNvramWord0F target_0209c28c
#define DWC_BM_Init target_02214f28
#define DWC_Auth_CheckWiFiIDNeedCreate target_022159c4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 KeepVersionText();
 gsiMemoryCallbacksSet();
 SendWmCommand12();
 DWCi_AUTH_MakeWiFiID();
 target_02244c54();
 target_02244d3c();
 target_02244e00();
 DWC_Acc_CheckFriendKey();
extern M2C_UNK DWCi_GsMalloc;
extern M2C_UNK DWCi_GsRealloc;
extern M2C_UNK DWCi_GsFree;
extern M2C_UNK DWCi_GsMemalign;
extern s32 target_02244dec();
s32 ReadNvramWord0F();
s32 DWC_BM_Init();
s32 DWC_Auth_CheckWiFiIDNeedCreate();
s32 target_02244e40();
s32 target_02244ea4();

s32 ov030_02244e10_usa_m2c(M2C_UNK arg0) {
    if ((target_02244e40() != 0) && (target_02244ea4(arg0) != 0)) {
        return 1;
    }
    return 0;
}

s32 ov030_02244ea4_usa_m2c(void) {
    if ((target_02244dec() & 8) == 8) {
        return 1;
    }
    return 0;
}

void ov030_02245088_usa_m2c(void *arg0, M2C_UNK arg1, M2C_UNK arg2) {
    DWC_Acc_CheckFriendKey(arg1, arg2, M2C_FIELD(arg0, s32 *, 0x24), 1);
}

void ov030_02244ee8_usa_m2c(u32 *arg0, s32 arg1) {
    target_02244d3c(arg0, arg1, 0xB, 0x1FFFFF);
}

void ov030_02244938_usa_m2c(void) {
    s32 sp0;

    if (ReadNvramWord0F(&sp0) != 0) {
        return;
    }
    if (sp0 == 0xF) {
        return;
    }
    SendWmCommand12(0xF);
}

s32 ov030_02244e78_usa_m2c(void) {
    s32 temp_r0;

    temp_r0 = target_02244dec();
    if (((temp_r0 & 0x10) == 0x10) && ((temp_r0 & 8) != 8)) {
        return 1;
    }
    return 0;
}

s32 ov030_02244cb0_usa_m2c(M2C_UNK arg0) {
    s32 temp_r4;
    s32 var_r4;
    s32 var_r5;

    var_r5 = 0;
    KeepVersionText(0x02000C18);
    temp_r4 = DWC_BM_Init(arg0);
    if (DWC_Auth_CheckWiFiIDNeedCreate() != 0) {
        DWCi_AUTH_MakeWiFiID(arg0);
        var_r5 = 1;
    }
    if (temp_r4 < 0) {
        if (var_r5 != 0) {
            var_r4 = 2;
        } else {
            var_r4 = 3;
        }
    } else if (var_r5 != 0) {
        var_r4 = 1;
    } else {
        var_r4 = 0;
    }
    gsiMemoryCallbacksSet(&DWCi_GsMalloc, &DWCi_GsFree, &DWCi_GsRealloc, &DWCi_GsMemalign);
    return var_r4;
}

s32 ov030_02244e40_usa_m2c(u32 *arg0) {
    s32 var_r0;

    if (target_02244e00() == 3) {
        if ((target_02244dec(arg0) & 4) == 4) {
            var_r0 = 1;
        } else {
            var_r0 = 0;
        }
        return var_r0;
    }
    return 0;
}

void ov030_02244964_usa_m2c(void) {
    SendWmCommand12(1);
}

s32 ov030_02244ec0_usa_m2c(void) {
    if ((target_02244dec() & 0x20) == 0x20) {
        return 1;
    }
    return 0;
}

void ov030_02244c48_usa_m2c(void) {
    target_02244c54();
}

void ov030_02244edc_usa_m2c(void) {
    target_02244e00();
}

