/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_ChangeScene target_0222de28
#define DWCi_SetParam_ target_0222de38
#define DWCi_GXlInvisible target_02243524
#define DWCi_FNTlDeleteBgLcd target_0224312c
#define DWCi_BTNlIsEnd target_022297dc
#define DWCi_SceneSetUsbReady1 target_0223b234
/* NAMES END */

typedef int s32;
typedef unsigned char u8;

 target_02229dc8();
 DWCi_ChangeScene();
 DWCi_SetParam_();
 DWCi_FNTlDeleteBgLcd();
 DWCi_GXlInvisible();
extern s32 DWCi_BTNlIsEnd();
extern s32 target_02238e70();
extern s32 DWCi_SceneSetUsbReady1();
extern s32 target_022429bc();
extern u8 target_0225578c;

void ov030_0223b15c_usa_context(void) {
    if (target_022429bc(0) != 0) {
        return;
    }
    if ((target_0225578c == 0) && (target_022429bc(1) != 0)) {
        return;
    }
    if (DWCi_BTNlIsEnd() == 0) {
        return;
    }
    DWCi_FNTlDeleteBgLcd(0);
    if (target_0225578c == 0) {
        target_02229dc8();
        DWCi_GXlInvisible(1, 1);
    }
    DWCi_GXlInvisible(0, 0x15);
    if (target_0225578c == 0) {
        DWCi_SetParam_(2, 1);
        DWCi_ChangeScene((s32 *) target_02238e70);
        return;
    }
    DWCi_SetParam_(2, 1);
    DWCi_ChangeScene((s32 *) DWCi_SceneSetUsbReady1);
}

