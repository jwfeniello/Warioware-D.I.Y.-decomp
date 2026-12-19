/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define sceneseteditaddress_endScene2 ov030_022347bc_usa_context
#define DWCi_ChangeScene target_0222de28
#define InitSetupWindow target_0223e494
#define DWCi_KB10lIsInit target_0222c5fc
#define sceneseteditaddress_endScene3 target_02234848
#define sceneseteditaddress_procWin target_02234a04
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 DWCi_ChangeScene();
 InitSetupWindow();
extern s32 DWCi_KB10lIsInit();
extern s32 sceneseteditaddress_endScene3();
extern s32 sceneseteditaddress_procWin();
extern s32 target_02234ce0();
extern void *target_02255744;

void sceneseteditaddress_endScene2(void) {
    u8 temp_r0;

    if (DWCi_KB10lIsInit() != 0) {
        return;
    }
    temp_r0 = M2C_FIELD(target_02255744, u8 *, 0x15);
    if (temp_r0 == 0) {
        DWCi_ChangeScene((s32 *) sceneseteditaddress_endScene3);
        return;
    }
    if (temp_r0 == 2) {
        InitSetupWindow(6, 3, 1, -1, 0);
        DWCi_ChangeScene((s32 *) target_02234ce0);
        return;
    }
    InitSetupWindow(0x47, 2, 1, -1, 0);
    DWCi_ChangeScene((s32 *) sceneseteditaddress_procWin);
}

