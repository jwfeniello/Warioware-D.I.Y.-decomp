/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define sceneoptmenu_procInit1 ov030_0222fc7c_usa_m2c
#define sceneoptmenu_endScene2 ov030_0222ff14_usa_m2c
#define sceneoptmenu_endScene1 ov030_0222feb0_usa_m2c
#define DWCi_ChangeScene target_0222de28
#define DWCi_SetParam_ target_0222de38
#define DWCi_CMNlButton target_02229ef0
#define DWCi_CMNlLoadResource target_02229e60
#define DWCi_EFFlFade target_022429e0
#define DWCi_GXlInvisible target_02243524
#define LoadBgScreenDataD target_02091c04
#define DWCi_BTNlEnd target_02229764
#define DWCi_FOCUSlDelete target_0222a254
#define DWCi_MOVlChangeCallback target_0222e1c4
#define DWCi_ARClRelease target_02242078
#define DWCi_OBJlDelete target_022443c0
#define str_char_jb5Info_nsc_l target_02251180
#define str_char_yb5Multi_nsc_l_0225120c target_0225120c
#define DWCi_BTNlIsEnd target_022297dc
#define DWCi_SceneMenu target_0222e98c
#define sceneoptmenu_procInit2 target_0222fcb8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 DWCi_BTNlEnd();
 target_02229dc8();
 DWCi_CMNlLoadResource();
 DWCi_CMNlButton();
 DWCi_FOCUSlDelete();
 DWCi_ChangeScene();
 DWCi_SetParam_();
 DWCi_MOVlChangeCallback();
 DWCi_ARClRelease();
 DWCi_EFFlFade();
 DWCi_GXlInvisible();
 DWCi_OBJlDelete();
extern M2C_UNK LoadBgScreenDataD;
extern M2C_UNK target_022302cc;
extern M2C_UNK str_char_jb5Info_nsc_l;
extern M2C_UNK str_char_yb5Multi_nsc_l_0225120c;
extern u8 target_02255708;
s32 DWCi_BTNlIsEnd();
s32 target_022429bc();
void DWCi_SceneMenu();
void target_0222ef04();
void target_0222f3ec();
void target_0222f514();
void target_0222f85c();
void sceneoptmenu_procInit2();
void target_0222ff14();
void target_022301f8();
void target_02230790();

void ov030_0222f820_usa_m2c(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    if (target_022429bc(0) != 0) {
        return;
    }
    DWCi_CMNlButton(2);
    DWCi_ChangeScene(target_0222f85c);
}

void ov030_0222f3c0_usa_m2c(void) {
    if (target_022429bc(0) != 0) {
        return;
    }
    DWCi_CMNlButton(5);
    DWCi_ChangeScene(target_0222f3ec);
}

void sceneoptmenu_procInit1(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    if (target_022429bc(0) != 0) {
        return;
    }
    DWCi_CMNlButton(0);
    DWCi_ChangeScene(sceneoptmenu_procInit2);
}

void ov030_0222f548_usa_m2c(void) {
    DWCi_CMNlLoadResource(&str_char_jb5Info_nsc_l, &LoadBgScreenDataD);
    M2C_FIELD((void *)0x04001008, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x04001008, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 2) & ~3) | 3);
    *(u16 *)0x04000008 = (*(u16 *)0x04000008 & ~3) | 3;
    M2C_FIELD((void *)0x0400000A, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x0400000A, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 2) & ~3) | 3);
}

void ov030_02230114_usa_m2c(void) {
    DWCi_CMNlLoadResource(&str_char_yb5Multi_nsc_l_0225120c, &LoadBgScreenDataD);
    M2C_FIELD((void *)0x04001008, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x04001008, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 2) & ~3) | 3);
    *(u16 *)0x04000008 = (*(u16 *)0x04000008 & ~3) | 3;
    M2C_FIELD((void *)0x0400000A, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x0400000A, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 2) & ~3) | 3);
}

void sceneoptmenu_endScene2(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    if (target_022429bc(0) != 0) {
        return;
    }
    if (DWCi_BTNlIsEnd() == 0) {
        return;
    }
    DWCi_OBJlDelete(M2C_FIELD(&target_02255708, s32 *, 8));
    DWCi_FOCUSlDelete();
    target_02229dc8();
    DWCi_ARClRelease(M2C_FIELD(&target_02255708, s32 *, 4));
    DWCi_GXlInvisible(1, 1);
    DWCi_GXlInvisible(0, 0x14);
    if (M2C_FIELD(&target_02255708, u8 *, 1) == 0) {
        DWCi_SetParam_(0, 0);
        DWCi_ChangeScene(DWCi_SceneMenu);
        return;
    }
    switch (M2C_FIELD(&target_02255708, u8 *, 0)) {
    case 0:
        DWCi_SetParam_(0, 1);
        DWCi_ChangeScene(target_0222f514);
        return;
    case 1:
        DWCi_SetParam_(0, 1);
        DWCi_ChangeScene(target_0222ef04);
        return;
    case 2:
        DWCi_SetParam_(0, 1);
        DWCi_ChangeScene(target_02230790);
        return;
    }
}

void ov030_022301c8_usa_m2c(void) {
    if (target_022429bc(0) != 0) {
        return;
    }
    DWCi_MOVlChangeCallback(&target_022302cc);
    DWCi_ChangeScene(target_022301f8);
}

void sceneoptmenu_endScene1(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    if (M2C_FIELD(&target_02255708, u8 *, 1) != 0) {
        DWCi_BTNlEnd();
    }
    DWCi_EFFlFade(3, 1, 1, 8);
    DWCi_EFFlFade(3, 0, 0x14, 8);
    DWCi_ChangeScene(target_0222ff14);
}

