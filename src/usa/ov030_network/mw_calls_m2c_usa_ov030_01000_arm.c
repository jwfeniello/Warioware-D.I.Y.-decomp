/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define sceneseteditaddress_procInit1 ov030_0223430c_usa_m2c
#define sceneseteditaddress_initGraphics ov030_022341fc_usa_m2c
#define DWCi_CMNlLoadResource target_02229e60
#define DWCi_ChangeScene target_0222de28
#define DWCi_KB10lSetShift target_0222c5e8
#define LoadBgScreenDataD target_02091c04
#define DWCi_CMNlButton target_02229ef0
#define DWCi_KB10lInit target_0222c23c
#define DWCi_KB10lSetErase target_0222c5c0
#define DWCi_KB10lSetInput target_0222c5d4
#define GX_LoadBGPltt target_0209182c
#define GX_LoadOBJPltt target_020918d8
#define LoadBgCharDataE target_02091e44
#define str_char_ybObjKb_ncl_l_02251368 target_02251368
#define str_char_jbBgStep3_ncg_l_0225137c target_0225137c
#define str_char_ybBgStep3_ncl_l_02251394 target_02251394
#define str_char_xb4EditAddr_nsc_l target_022513ac
#define str_char_jb4Error_nsc_l target_022513dc
#define DWCUtilAddressEdit_IsNumberFull target_022346d8
#define scenesetedit32_procInit1 target_0223378c
#define sceneseteditaddress_procInit2 target_02234398
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 DWCi_CMNlLoadResource();
 DWCi_CMNlButton();
 DWCi_KB10lInit();
 DWCi_KB10lSetErase();
 DWCi_KB10lSetInput();
 DWCi_KB10lSetShift();
 DWCi_ChangeScene();
 target_0223d1e0();
extern M2C_UNK GX_LoadBGPltt;
extern M2C_UNK GX_LoadOBJPltt;
extern M2C_UNK LoadBgScreenDataD;
extern M2C_UNK LoadBgCharDataE;
extern s32 *target_02255744;
extern u8 str_char_ybObjKb_ncl_l_02251368;
extern u8 str_char_jbBgStep3_ncg_l_0225137c;
extern u8 str_char_ybBgStep3_ncl_l_02251394;
extern u8 str_char_xb4EditAddr_nsc_l;
extern u8 str_char_jb4Error_nsc_l;
extern void *target_02255740;
s32 DWCUtilAddressEdit_IsNumberFull();
s32 target_0223e818();
s32 target_022429bc();
void scenesetedit32_procInit1();
void target_0223430c();
void sceneseteditaddress_procInit2();
void target_022351d0();

void sceneseteditaddress_procInit1(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    if (target_022429bc(0) != 0) {
        return;
    }
    DWCi_KB10lInit();
    target_0223d1e0(0x14);
    if (M2C_FIELD(target_02255744, u8 *, 0x14) == 0) {
        DWCi_KB10lSetErase(0);
        DWCi_KB10lSetShift(0);
    } else {
        if (DWCUtilAddressEdit_IsNumberFull(0x1A) != 0) {
            DWCi_KB10lSetInput(0);
        }
        DWCi_KB10lSetShift(0);
    }
    DWCi_ChangeScene(sceneseteditaddress_procInit2);
}

void sceneseteditaddress_initGraphics(void) {
    DWCi_CMNlLoadResource(&str_char_ybObjKb_ncl_l_02251368, &GX_LoadOBJPltt);
    DWCi_CMNlLoadResource(&str_char_jbBgStep3_ncg_l_0225137c, &LoadBgCharDataE);
    DWCi_CMNlLoadResource(&str_char_ybBgStep3_ncl_l_02251394, &GX_LoadBGPltt);
    DWCi_CMNlLoadResource(&str_char_xb4EditAddr_nsc_l, &LoadBgScreenDataD);
    M2C_FIELD((void *)0x04001008, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x04001008, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 2) & ~3) | 3);
    *(u16 *)0x04000008 = (*(u16 *)0x04000008 & ~3) | 2;
    M2C_FIELD((void *)0x0400000A, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x0400000A, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 2) & ~3) | 3);
}

void ov030_02234044_usa_m2c(void) {
    s32 *temp_r3;

    if (target_0223e818() != 0) {
        return;
    }
    temp_r3 = M2C_FIELD(target_02255740, s32 **, 4);
    *temp_r3 &= 0xC1FFFCFF;
    DWCi_ChangeScene(scenesetedit32_procInit1);
}

void ov030_02234d0c_usa_m2c(void) {
    s32 *temp_r3;

    if (target_0223e818() != 0) {
        return;
    }
    temp_r3 = M2C_FIELD(target_02255744, s32 **, 4);
    *temp_r3 &= 0xC1FFFCFF;
    DWCi_ChangeScene(target_0223430c);
}

void ov030_02234d6c_usa_m2c(void) {
    DWCi_CMNlLoadResource(&str_char_jb4Error_nsc_l, &LoadBgScreenDataD);
    M2C_FIELD((void *)0x04001008, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x04001008, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 2) & ~3) | 3);
    *(u16 *)0x04000008 = (*(u16 *)0x04000008 & ~3) | 3;
    M2C_FIELD((void *)0x0400000A, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x0400000A, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 2) & ~3) | 3);
}

void ov030_02235194_usa_m2c(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    if (target_022429bc(0) != 0) {
        return;
    }
    DWCi_CMNlButton(4);
    DWCi_ChangeScene(target_022351d0);
}

