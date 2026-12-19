/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_ChangeScene target_0222de28
#define DWCi_SetParam_ target_0222de38
#define MI_CpuFill8 target_0209561c
#define DWCi_SetParam2_ target_0222de74
#define DWCi_ARClRelease target_02242078
#define DWCi_GXlInvisible target_02243524
#define DWCi_OBJlDelete target_022443c0
#define str_char_ybObjMain_ncl_l_0225144c target_0225144c
#define DWCi_BACKUPlConvMaskCidr target_022146d0
#define GX_LoadOBJPltt target_020918d8
#define DWCi_CMNlLoadResource target_02229e60
#define DWCi_FOCUSlDelete target_0222a254
#define DWCi_SceneSetEdit32 target_02233548
#define DWCi_SceneSetEditAddress target_02234088
#define DWCi_SceneSetSelectWay target_02239bb0
#define DWCi_SCREENlEnd target_0223b870
#define DWCi_SBlEnd target_0223bafc
#define DWCi_FNTlDeleteBgLcd target_0224312c
#define LoadNetworkProfile target_0223c9fc_a2702905393
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

extern M2C_UNK str_char_ybObjMain_ncl_l_0225144c;
extern M2C_UNK target_0225574c;
extern void *target_02255754;
s32 target_02229dc8(void);
s8 DWCi_BACKUPlConvMaskCidr(s32);
u8 target_022429bc(s32);
void * target_0223c5d8(void);
void GX_LoadOBJPltt(s32, s32, u32);
void MI_CpuFill8(u32, s32, u32);
void DWCi_CMNlLoadResource(void *, M2C_UNK *);
void DWCi_FOCUSlDelete(void);
void DWCi_ChangeScene(M2C_UNK *);
void DWCi_SetParam_(s32, s32);
void DWCi_SetParam2_(s32, s32);
void DWCi_SceneSetEdit32(void);
void DWCi_SceneSetEditAddress(void);
void target_02237868(void);
void target_02238e70(void);
void DWCi_SceneSetSelectWay(void);
void target_0223a368(void);
void DWCi_SCREENlEnd(void);
void DWCi_SBlEnd(void);
void DWCi_ARClRelease(s32);
void DWCi_FNTlDeleteBgLcd(s32);
void DWCi_GXlInvisible(s32, s32);
void target_022438d8(void **);
void DWCi_OBJlDelete(s32 *);
void target_02244c48(s32, s32);

void ov030_02236060_usa_narrow_args(void) {
    extern void LoadNetworkProfile(s32);
    s32 *temp_r0;
    s32 var_r4;
    s32 var_r5;
    s32 var_r5_2;
    u8 temp_r0_2;
    void *temp_r0_3;

    if (target_022429bc(1) != 0) {
        return;
    }
    if (target_022429bc(0) != 0) {
        return;
    }
    target_02244c48(0, M2C_FIELD(M2C_FIELD(&target_0225574c, void **, 8), s32 *, 0));
    target_02244c48(1, M2C_FIELD(M2C_FIELD(&target_0225574c, void **, 8), s32 *, 0x3C));
    var_r5 = 0;
    do {
        DWCi_OBJlDelete(M2C_FIELD((M2C_FIELD(&target_0225574c, void **, 8) + (var_r5 * 4)), s32 **, 0x18));
        var_r5 += 1;
    } while (var_r5 < 7);
    temp_r0 = M2C_FIELD(M2C_FIELD(&target_0225574c, void **, 8), s32 **, 0x34);
    if (temp_r0 != NULL) {
        DWCi_OBJlDelete(temp_r0);
    }
    DWCi_SBlEnd();
    DWCi_FNTlDeleteBgLcd(0);
    DWCi_FOCUSlDelete();
    if (M2C_FIELD(M2C_FIELD(&target_0225574c, void **, 8), u8 *, 0x40) != 0xC) {
        target_02229dc8();
    }
    DWCi_SCREENlEnd();
    DWCi_ARClRelease(M2C_FIELD(M2C_FIELD(&target_0225574c, void **, 8), s32 *, 8));
    var_r5_2 = 0;
    do {
        DWCi_ARClRelease(M2C_FIELD((M2C_FIELD(&target_0225574c, void **, 8) + (var_r5_2 * 4)), s32 *, 0xC));
        var_r5_2 += 1;
    } while (var_r5_2 < 2);
    DWCi_CMNlLoadResource(&str_char_ybObjMain_ncl_l_0225144c, (s32 *) GX_LoadOBJPltt);
    DWCi_GXlInvisible(1, 1);
    DWCi_GXlInvisible(0, 0x1D);
    M2C_FIELD((void *)0x04000010, s32 *, 0) = 0;
    M2C_FIELD((void *)0x04000010, s32 *, 8) = 0;
    *(u16 *)0x0400000C = (*(u16 *)0x0400000C & 0x43) | 0xE10;
    temp_r0_2 = M2C_FIELD(M2C_FIELD(&target_0225574c, void **, 8), u8 *, 0x40);
    switch (temp_r0_2) {
    default:
        break;
    case 0:
    case 1:
        DWCi_SetParam2_((s32) temp_r0_2, 0);
        DWCi_SetParam_(2, 0);
        DWCi_ChangeScene((s32 *) DWCi_SceneSetEdit32);
        break;
    case 4:
    case 5:
    case 6:
    case 9:
    case 10:
        var_r4 = temp_r0_2 - 4;
        if ((u32) temp_r0_2 >= 9U) {
            var_r4 -= 2;
        }
        DWCi_SetParam_(2, 0);
        DWCi_SetParam2_(var_r4, 0);
        DWCi_ChangeScene((s32 *) DWCi_SceneSetEditAddress);
        break;
    case 11:
        temp_r0_3 = target_0223c5d8();
        M2C_FIELD(temp_r0_3, s8 *, 0xD0) = DWCi_BACKUPlConvMaskCidr(temp_r0_3 + 0xF0);
        if (M2C_FIELD(temp_r0_3, u8 *, 0xF5) != 0) {
            MI_CpuFill8((u32) (temp_r0_3 + 0xC0), 0, 4U);
            MI_CpuFill8((u32) (temp_r0_3 + 0xC4), 0, 4U);
            MI_CpuFill8((u32) (temp_r0_3 + 0xF0), 0, 4U);
            M2C_FIELD(temp_r0_3, s8 *, 0xD0) = 0;
        }
        if (M2C_FIELD(temp_r0_3, u8 *, 0xF6) != 0) {
            MI_CpuFill8((u32) (temp_r0_3 + 0xC8), 0, 8U);
        }
        DWCi_SetParam_(2, 0);
        DWCi_SetParam2_(0, 0);
        DWCi_ChangeScene((s32 *) target_0223a368);
        break;
    case 12:
        DWCi_SetParam_(0, 0);
        DWCi_ChangeScene((s32 *) target_02237868);
        break;
    case 13:
        if (M2C_FIELD(&target_0225574c, u8 *, 1) == 0) {
            DWCi_SetParam_(2, 1);
            DWCi_ChangeScene((s32 *) target_02238e70);
        } else {
            LoadNetworkProfile(M2C_FIELD(target_0223c5d8(), u8 *, 0xF4));
            DWCi_SetParam_(0, 1);
            DWCi_ChangeScene((s32 *) DWCi_SceneSetSelectWay);
        }
        break;
    }
    target_022438d8(&target_02255754);
}

