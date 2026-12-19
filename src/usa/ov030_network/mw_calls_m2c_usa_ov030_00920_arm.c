/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_ChangeScene target_0222de28
#define DWCi_CMNlLoadResource target_02229e60
#define DWCi_EFFlFade target_022429e0
#define DWCi_BTNlEnd target_02229764
#define DWCi_CMNlStep target_02229ea0
#define DWCi_CMNlMsgDraw target_02229f28
#define DWCi_SetParam_ target_0222de38
#define DWCi_GXlInvisible target_02243524
#define LoadBgScreenDataD target_02091c04
#define DWCi_TSKlForm target_02244b80
#define scenesetaossbutton_endScene target_02231b58
#define DWCi_ANIMElInitEx target_02229494
#define DWCi_ANIMElEnd target_02229564
#define DWCi_BTNlDisable target_02229820
#define DWCi_CMNlButton target_02229ef0
#define DWCi_AOSSlInit target_0222d790
#define DWCi_GetParam2_ target_0222de88
#define DWCi_MOVlEnd target_0222e14c
#define DWCi_MOVlChangeCallback target_0222e1c4
#define scenesetaossbutton_input target_02231ad0
#define scenesetaossbutton_draw target_02231b08
#define scenesetaossbutton_button target_02231b0c
#define scenesetaplist_initGraphics target_02232084
#define scenesetaplist_initScrollBar target_022321d8
#define PrepareAccessPointSprites target_02232280
#define scenesetaplist_drawApInfo target_02232d1c
#define scenesetaplist_dispFocus target_02233234
#define DWCi_FNTlDeleteBgLcd target_0224312c
#define GX_LoadBGPltt target_0209182c
#define LoadBgCharDataE target_02091e44
#define str_char_jbBgStep3_ncg_l_02251284 target_02251284
#define str_char_ybBgStep3_ncl_l_0225129c target_0225129c
#define str_char_xb4Multi_nsc_l_022512b4 target_022512b4
#define str_char_xb4Multi_nsc_l_022512c8 target_022512c8
#define DWCi_BTNlGet target_02229794
#define DWCi_BTNlIsEnd target_022297dc
#define DWCi_MOVlIsEnd target_0222e1a8
#define DWCi_FNTlFormBgEx target_02242ec8
#define DWCi_SEARCHlGetApInfo target_0223c2ec
#define scenesetaossbutton_procScene target_022319fc
#define scenesetaplist_procInit target_022323f4
#define scenesetaplist_taskVBlank target_022331d8
#define DWCi_SceneSetSelectWay target_02239bb0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 DWCi_ANIMElInitEx();
 DWCi_ANIMElEnd();
 DWCi_BTNlEnd();
 DWCi_BTNlDisable();
 target_02229cf4();
 target_02229dc8();
 DWCi_CMNlLoadResource();
 DWCi_CMNlStep();
 DWCi_CMNlButton();
 DWCi_CMNlMsgDraw();
 target_0222a37c();
 DWCi_AOSSlInit();
 target_0222d8a0();
 DWCi_ChangeScene();
 DWCi_SetParam_();
 DWCi_GetParam2_();
 DWCi_MOVlEnd();
 DWCi_MOVlChangeCallback();
 target_0223187c();
 scenesetaossbutton_input();
 scenesetaossbutton_draw();
 scenesetaossbutton_button();
 target_02231df4();
 scenesetaplist_initGraphics();
 scenesetaplist_initScrollBar();
 PrepareAccessPointSprites();
 scenesetaplist_drawApInfo();
 scenesetaplist_dispFocus();
 target_0223d1e0();
 target_0223d248();
 DWCi_EFFlFade();
 target_02242be0();
 DWCi_FNTlDeleteBgLcd();
 DWCi_GXlInvisible();
extern M2C_UNK GX_LoadBGPltt;
extern M2C_UNK LoadBgScreenDataD;
extern M2C_UNK LoadBgCharDataE;
extern M2C_UNK str_char_jbBgStep3_ncg_l_02251284;
extern M2C_UNK str_char_ybBgStep3_ncl_l_0225129c;
extern M2C_UNK str_char_xb4Multi_nsc_l_022512b4;
extern M2C_UNK str_char_xb4Multi_nsc_l_022512c8;
extern M2C_UNK target_02255738;
extern u8 target_02255728;
extern u8 target_0225572c;
extern u8 target_02255734;
s32 DWCi_BTNlGet();
s32 DWCi_BTNlIsEnd();
s32 DWCi_MOVlIsEnd();
s32 target_022429bc();
s32 DWCi_FNTlFormBgEx();
s32 DWCi_TSKlForm();
s8 DWCi_SEARCHlGetApInfo();
void * target_022438b4();
void target_022315f0();
void target_02231628();
void target_022316a8();
void target_02231924();
void target_022319b4();
void scenesetaossbutton_procScene();
void scenesetaossbutton_endScene();
void target_02231bf8();
void target_02231cd4();
void target_02231db8();
void target_02231e60();
void scenesetaplist_procInit();
void scenesetaplist_taskVBlank();
void DWCi_SceneSetSelectWay();

void ov030_022317a0_usa_m2c(s32 arg0) {
    target_0223d248();
    if (arg0 == 0) {
        target_02255728 = 1;
        target_0223d1e0(0x10);
    } else {
        target_02255728 = 2;
        target_0223d1e0(0x12);
    }
    DWCi_MOVlChangeCallback(0);
    DWCi_ChangeScene(target_022315f0);
}

void ov030_0223187c_usa_m2c(void) {
    DWCi_CMNlLoadResource(&str_char_jbBgStep3_ncg_l_02251284, &LoadBgCharDataE);
    DWCi_CMNlLoadResource(&str_char_ybBgStep3_ncl_l_0225129c, &GX_LoadBGPltt);
    DWCi_CMNlLoadResource(&str_char_xb4Multi_nsc_l_022512b4, &LoadBgScreenDataD);
    M2C_FIELD((void *)0x04001008, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x04001008, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 2) & ~3) | 3);
    *(u16 *)0x04000008 = (*(u16 *)0x04000008 & ~3) | 3;
    M2C_FIELD((void *)0x0400000A, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x0400000A, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 2) & ~3) | 3);
}

void ov030_022315f0_usa_m2c(void) {
    if (target_02255728 == 0) {
        DWCi_MOVlEnd();
    }
    DWCi_BTNlDisable();
    target_02242be0(8);
    DWCi_ChangeScene(target_02231628);
}

void ov030_02231628_usa_m2c(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    if ((target_02255728 == 0) && (DWCi_MOVlIsEnd() == 0)) {
        return;
    }
    DWCi_BTNlEnd();
    if (target_02255728 == 0) {
        DWCi_EFFlFade(3, 1, 1, 8);
    }
    DWCi_EFFlFade(3, 0, 0x15, 8);
    DWCi_ChangeScene(target_022316a8);
}

s32 ov030_022317fc_usa_m2c(void) {
    if (((s32) (*(u16 *)0x027FFFA8 & 0x8000) >> 0xF) != 0) {
        return 1;
    }
    return 0;
}

void ov030_02231978_usa_m2c(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    if (target_022429bc(0) != 0) {
        return;
    }
    DWCi_CMNlButton(1);
    DWCi_ChangeScene(target_022319b4);
}

void ov030_022319b4_usa_m2c(void) {
    if (DWCi_BTNlGet() == -2) {
        return;
    }
    M2C_FIELD(&target_0225572c, s32 *, 4) = DWCi_TSKlForm(1, target_02231cd4, 0, 0x78);
    DWCi_ChangeScene(scenesetaossbutton_procScene);
}

void ov030_0223181c_usa_m2c(void) {
    M2C_FIELD(&target_0225572c, s16 *, 2) = 0;
    target_0223187c();
    target_0222a37c();
    target_02229cf4(0x36, -1, 0);
    DWCi_CMNlStep(2);
    DWCi_CMNlMsgDraw(0x22);
    DWCi_ANIMElInitEx(0);
    DWCi_AOSSlInit();
    target_0223d1e0(0xB);
    DWCi_ChangeScene(target_02231924);
}

void ov030_02231b94_usa_m2c(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    DWCi_BTNlEnd();
    if (target_0225572c == 0) {
        DWCi_EFFlFade(3, 1, 1, 8);
    }
    DWCi_EFFlFade(3, 0, 0x15, 8);
    DWCi_ChangeScene(target_02231bf8);
}

void ov030_02231bf8_usa_m2c(void) {
    M2C_UNK var_r0;

    if (target_022429bc(0) != 0) {
        return;
    }
    if ((target_0225572c == 0) && (target_022429bc(1) != 0)) {
        return;
    }
    if (DWCi_BTNlIsEnd() == 0) {
        return;
    }
    if (target_0225572c != 0) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    target_0222d8a0(var_r0);
    DWCi_ANIMElEnd();
    DWCi_FNTlDeleteBgLcd(0);
    if (target_0225572c == 0) {
        target_02229dc8();
        DWCi_GXlInvisible(1, 1);
    }
    DWCi_GXlInvisible(0, 0x15);
    if (target_0225572c == 0) {
        DWCi_SetParam_(2, 1);
        DWCi_ChangeScene(DWCi_SceneSetSelectWay);
        return;
    }
    DWCi_SetParam_(0, 0);
    DWCi_ChangeScene(target_02231db8);
}

void ov030_02231db8_usa_m2c(void) {
    target_02255734 = 0;
    target_02231df4();
    target_0222a37c();
    DWCi_CMNlMsgDraw(0x23);
    target_0223d1e0(0x10);
    DWCi_ChangeScene(target_02231e60);
}

void ov030_02231d88_usa_m2c(void) {
    target_0223d248();
    target_0223d1e0(7);
    target_0225572c = 0;
    DWCi_ChangeScene(scenesetaossbutton_endScene);
}

void ov030_02231d3c_usa_m2c(void) {
    scenesetaossbutton_input();
    scenesetaossbutton_draw();
    scenesetaossbutton_button();
    M2C_FIELD(&target_0225572c, u16 *, 2) = (u16) (M2C_FIELD(&target_0225572c, u16 *, 2) + 1);
    if ((u32) M2C_FIELD(&target_0225572c, u16 *, 2) < 0x438U) {
        return;
    }
    target_0223d248();
    DWCi_ChangeScene(scenesetaossbutton_endScene);
}

void ov030_02231fac_usa_m2c(void) {
    s32 sp0;

    M2C_FIELD(&target_02255738, void **, 4) = target_022438b4(0x5C, 4);
    DWCi_GetParam2_(&sp0, 0);
    if (sp0 == 0) {
        M2C_FIELD(&target_02255738, s8 *, 0) = 0;
        M2C_FIELD(&target_02255738, s16 *, 2) = 0;
    }
    M2C_FIELD(M2C_FIELD(&target_02255738, void **, 4), s8 *, 0x51) = DWCi_SEARCHlGetApInfo(M2C_FIELD(&target_02255738, void **, 4));
    scenesetaplist_initGraphics();
    target_0222a37c();
    target_02229cf4(0x34, -1, 0);
    DWCi_CMNlStep(2);
    scenesetaplist_initScrollBar();
    PrepareAccessPointSprites();
    M2C_FIELD(M2C_FIELD(&target_02255738, void **, 4), s32 *, 0xC) = DWCi_FNTlFormBgEx(0, 0);
    M2C_FIELD(M2C_FIELD(&target_02255738, void **, 4), s32 *, 0x3C) = DWCi_TSKlForm(1, scenesetaplist_taskVBlank, 0, 0x6E);
    scenesetaplist_drawApInfo();
    scenesetaplist_dispFocus();
    DWCi_ChangeScene(scenesetaplist_procInit);
}

void ov030_02231df4_usa_m2c(void) {
    DWCi_CMNlLoadResource(&str_char_xb4Multi_nsc_l_022512c8, &LoadBgScreenDataD);
    M2C_FIELD((void *)0x04001008, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x04001008, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 2) & ~3) | 3);
    M2C_FIELD((void *)0x0400000A, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x0400000A, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 2) & ~3) | 3);
}

