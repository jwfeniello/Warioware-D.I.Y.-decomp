/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_ChangeScene target_0222de28
#define DWCi_SetParam_ target_0222de38
#define DWCi_GXlInvisible target_02243524
#define DWCi_FNTlDeleteBgLcd target_0224312c
#define DWCi_BTNlIsEnd target_022297dc
#define DWCi_SceneOptMenu target_0222f9c4
/* NAMES END */

typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 target_02229dc8();
 DWCi_ChangeScene();
 DWCi_SetParam_();
 DWCi_FNTlDeleteBgLcd();
 DWCi_GXlInvisible();
extern s32 DWCi_BTNlIsEnd();
extern s32 DWCi_SceneOptMenu();
extern s32 target_02230564();
extern s32 target_02231424();
extern s32 target_022429bc();
extern u8 target_02255718;
extern u8 target_02255720;

void ov030_02230f84_usa_context(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    if (target_022429bc(0) != 0) {
        return;
    }
    if (DWCi_BTNlIsEnd() == 0) {
        return;
    }
    DWCi_FNTlDeleteBgLcd(0);
    if (M2C_FIELD(&target_02255720, u8 *, 1) == 0) {
        target_02229dc8();
        DWCi_GXlInvisible(1, 1);
    }
    DWCi_GXlInvisible(0, 0x15);
    if (M2C_FIELD(&target_02255720, u8 *, 1) == 0) {
        DWCi_SetParam_(0, 1);
        DWCi_ChangeScene((s32 *) DWCi_SceneOptMenu);
        return;
    }
    DWCi_SetParam_(0, 1);
    DWCi_ChangeScene((s32 *) target_02231424);
}

void ov030_02230a24_usa_context(void) {
    if (target_022429bc(0) != 0) {
        return;
    }
    if ((target_02255718 == 0) && (target_022429bc(1) != 0)) {
        return;
    }
    if (DWCi_BTNlIsEnd() == 0) {
        return;
    }
    DWCi_FNTlDeleteBgLcd(0);
    if (target_02255718 == 0) {
        target_02229dc8();
        DWCi_GXlInvisible(1, 1);
    }
    DWCi_GXlInvisible(0, 0x15);
    if (target_02255718 == 0) {
        DWCi_SetParam_(0, 1);
        DWCi_ChangeScene((s32 *) DWCi_SceneOptMenu);
        return;
    }
    DWCi_SetParam_(0, 1);
    DWCi_ChangeScene((s32 *) target_02230564);
}

