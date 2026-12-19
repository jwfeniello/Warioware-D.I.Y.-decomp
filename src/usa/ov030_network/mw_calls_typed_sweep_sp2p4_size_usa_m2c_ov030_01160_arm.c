/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define scenesetselectap_endScene2 ov030_022394ac_usa_m2c_sweep_sp2p4_natural_s
#define DWCi_ChangeScene target_0222de28
#define DWCi_SetParam_ target_0222de38
#define DWCi_CELLlDelete target_02242388
#define DWCi_GXlInvisible target_02243524
#define DWCi_CMNlLoadResource target_02229e60
#define DWCi_FOCUSlDelete target_0222a254
#define DWCi_SetParam2_ target_0222de74
#define DWCi_ARClRelease target_02242078
#define GX_LoadOBJPltt target_020918d8
#define str_char_ybObjMain_ncl_l_022515d4 target_022515d4
#define scenesetselectap_endScene2_bss_02255770 target_02255770
#define DWCi_BTNlIsEnd target_022297dc
#define DWCi_STEPlIsEnd target_0223dcf0
#define DWCi_SceneMenu target_0222e98c
#define DWCUtilAddressSettings_Init target_0223538c
#define DWCi_SceneSetSelectWay target_02239bb0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 target_02229dc8();
 DWCi_CMNlLoadResource();
 DWCi_FOCUSlDelete();
 DWCi_ChangeScene();
 DWCi_SetParam_();
 DWCi_SetParam2_();
 target_02237858();
 DWCi_ARClRelease();
 DWCi_CELLlDelete();
 DWCi_GXlInvisible();
 target_022438d8();
extern M2C_UNK GX_LoadOBJPltt;
extern M2C_UNK str_char_ybObjMain_ncl_l_022515d4;
extern M2C_UNK scenesetselectap_endScene2_bss_02255770;
extern u8 target_0225576c;
s32 DWCi_BTNlIsEnd();
s32 DWCi_STEPlIsEnd();
s32 target_022429bc();
void * target_0223c5d8();
void DWCi_SceneMenu();
void DWCUtilAddressSettings_Init();
void DWCi_SceneSetSelectWay();
void target_0223ae88();

void scenesetselectap_endScene2(void) {
    u32 var_r5;
    u32 var_r5_2;

    if (target_022429bc(1) != 0) {
        return;
    }
    if (target_022429bc(0) != 0) {
        return;
    }
    if (DWCi_STEPlIsEnd() == 0) {
        return;
    }
    if (DWCi_BTNlIsEnd() == 0) {
        return;
    }
    var_r5 = 0;
    do {
        if (M2C_FIELD((M2C_FIELD(&target_0225576c, void **, 4) + (var_r5 * 4)), s32 *, 4) != 0) {
            DWCi_CELLlDelete();
        }
        var_r5 += 1;
    } while (var_r5 < 3U);
    var_r5_2 = 0;
    do {
        if (M2C_FIELD((M2C_FIELD(&target_0225576c, void **, 4) + (var_r5_2 * 4)), s32 *, 0x10) != 0) {
            DWCi_CELLlDelete();
        }
        var_r5_2 += 1;
    } while (var_r5_2 < 3U);
    DWCi_FOCUSlDelete();
    target_02229dc8();
    DWCi_ARClRelease(M2C_FIELD(M2C_FIELD(&target_0225576c, void **, 4), s32 *, 0));
    DWCi_CMNlLoadResource(&str_char_ybObjMain_ncl_l_022515d4, &GX_LoadOBJPltt);
    DWCi_GXlInvisible(1, 1);
    DWCi_GXlInvisible(0, 0x14);
    if (M2C_FIELD(M2C_FIELD(&target_0225576c, void **, 4), u8 *, 0x1D) == 2) {
        DWCi_SetParam_(0, 0);
        DWCi_ChangeScene(DWCi_SceneMenu);
    } else {
        switch (M2C_FIELD(&target_0225576c, u8 *, 0)) {
        default:
            break;
        case 0:
        case 1:
        case 2:
            DWCi_SetParam_(2, 0);
            if (M2C_FIELD(target_0223c5d8(), u8 *, 0xE7) == 0xFF) {
                DWCi_ChangeScene(DWCi_SceneSetSelectWay);
            } else {
                DWCi_SetParam2_(0, 0);
                target_02237858(0);
                DWCi_ChangeScene(DWCUtilAddressSettings_Init);
            }
            break;
        case 3:
            DWCi_SetParam_(2, 1);
            DWCi_ChangeScene(target_0223ae88);
            break;
        }
    }
    target_022438d8(&scenesetselectap_endScene2_bss_02255770);
}

