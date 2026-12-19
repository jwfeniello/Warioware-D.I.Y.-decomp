/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_ChangeScene target_0222de28
#define DWCi_BTNlDisable target_02229820
#define InitSetupWindow target_0223e494
#define DWCi_SEARCHlGetApInfo target_0223c2ec
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 DWCi_BTNlDisable();
 DWCi_ChangeScene();
 target_0223d1e0();
 target_0223d248();
 InitSetupWindow();
extern u8 target_02255768;
s32 DWCi_SEARCHlGetApInfo();
void target_02238ce8();
void target_02238e24();

void ov030_02238b6c_usa_m2c_sweep_sp2p4_natural(void) {
    void *sp4;
    s32 temp_r0;
    s32 var_r2;
    void *var_r3;

    M2C_FIELD(&target_02255768, u16 *, 2) = (u16) (M2C_FIELD(&target_02255768, u16 *, 2) + 1);
    if ((u32) M2C_FIELD(&target_02255768, u16 *, 2) < 0x12CU) {
        return;
    }
    target_0223d248();
    temp_r0 = DWCi_SEARCHlGetApInfo(&sp4);
    if (temp_r0 == 0) {
        M2C_FIELD(&target_02255768, u8 *, 0) = 2;
        InitSetupWindow(0xF, 1, 1, -1, 0);
        target_0223d1e0(0x12);
        DWCi_BTNlDisable();
        DWCi_ChangeScene(target_02238e24);
        return;
    }
    var_r2 = 0;
    if (temp_r0 > 0) {
        var_r3 = sp4;
loop_6:
        if (M2C_FIELD(var_r3, u8 *, 0x28) == 2) {
            var_r2 += 1;
            var_r3 += 0x2A;
            if (var_r2 < temp_r0) {
                goto loop_6;
            }
        }
    }
    if (var_r2 == temp_r0) {
        M2C_FIELD(&target_02255768, u8 *, 0) = 3;
        InitSetupWindow(0xE, 1, 1, -1, 0);
        target_0223d1e0(0x12);
        DWCi_BTNlDisable();
        DWCi_ChangeScene(target_02238e24);
        return;
    }
    M2C_FIELD(&target_02255768, u8 *, 0) = 1;
    target_0223d1e0(0xF);
    DWCi_ChangeScene(target_02238ce8);
}

