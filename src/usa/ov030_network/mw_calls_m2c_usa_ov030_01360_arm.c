/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_MOV_MBP_IsBootableAll ov030_0223f5a8_usa_m2c
#define window_dispCell ov030_0223ecd8_usa_m2c
#define DWCi_MOV_WH_StateOutSetParentWEPKey ov030_0223fe80_usa_m2c
#define window_taskEnd ov030_0223ee24_usa_m2c
#define MBPi_CheckAllReboot ov030_0223f71c_usa_m2c
#define window_taskEnd2 ov030_0223eef0_usa_m2c
#define DWCi_MOV_WH_StateOutSetParentParam ov030_0223fdb0_usa_m2c
#define DWCi_MOV_WH_StateInSetParentParam ov030_0223fd6c_usa_m2c
#define DWCi_MOV_WH_SetError ov030_0223fd4c_usa_m2c
#define DWCi_MOV_WH_ChangeSysState target_0223fcd0
#define DWCi_TSKlChangeFunc target_02244c20
#define SetBlendFadeBrightness target_02091460
#define DWCi_MOV_WH_StateInStartParent target_0223feb8
#define HaltIfNotInitializedLocked target_020a4de4
#define DWCi_CELLlSetEffect target_0224241c
#define WM_SetParentParameter target_0209f090
#define MB_CommIsBootable target_020a0bb0
#define DWCi_MOV_WH_StateInSetParentWEPKey target_0223fe1c
#define DWCi_CELLlGetObjNum target_02242414
#define window_taskMove target_0223e894
#define window_taskEnd1 target_0223ee60
#define window_taskEnd3 target_0223ef4c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 SetBlendFadeBrightness();
 HaltIfNotInitializedLocked();
 DWCi_MOV_WH_ChangeSysState();
 target_0223fd4c();
 DWCi_CELLlSetEffect();
 target_02242690();
 DWCi_TSKlChangeFunc();
extern M2C_UNK target_022557c4;
extern u16 *target_022557c0;
extern void *target_022557bc;
s32 WM_SetParentParameter();
s32 MB_CommIsBootable();
s32 DWCi_MOV_WH_StateInSetParentWEPKey();
s32 DWCi_MOV_WH_StateInStartParent();
s32 DWCi_CELLlGetObjNum();
void window_taskMove();
void window_taskEnd1();
void window_taskEnd3();
void target_0223fdb0();

void ov030_0223e834_usa_m2c(s32 arg0) {
    M2C_FIELD(target_022557bc, s8 *, 0x1A) = (s8) (M2C_FIELD(target_022557bc, s8 *, 0x1A) - 1);
    SetBlendFadeBrightness(0x04000050, M2C_FIELD(target_022557bc, s8 *, 0x1A));
    if ((s32) M2C_FIELD(target_022557bc, s8 *, 0x1A) > -0xC) {
        return;
    }
    DWCi_TSKlChangeFunc(arg0, window_taskMove);
}

s32 DWCi_MOV_MBP_IsBootableAll(void) {
    u16 var_r6;

    if (M2C_FIELD(target_022557c0, u16 *, 2) == 0) {
        return 0;
    }
    var_r6 = 1;
loop_3:
    if ((M2C_FIELD(target_022557c0, u16 *, 2) & (1 << var_r6)) && (MB_CommIsBootable(var_r6) == 0)) {
        return 0;
    }
    var_r6 += 1;
    if ((u32) var_r6 >= 0x10U) {
        return 1;
    }
    goto loop_3;
}

void window_dispCell(s32 arg0, s32 arg1) {
    M2C_UNK sp4;
    s32 sp0;
    s32 temp_r0;
    s32 var_r2;
    s32 var_r8;

    temp_r0 = DWCi_CELLlGetObjNum();
    var_r8 = 0;
    if (temp_r0 <= 0) {
        return;
    }
    do {
        target_02242690(arg0, var_r8, &sp4, &sp0);
        if ((sp0 >= arg1) && (sp0 < 0xC0)) {
            var_r2 = 0;
        } else {
            var_r2 = 0x200;
        }
        DWCi_CELLlSetEffect(arg0, var_r8, var_r2, 0);
        var_r8 += 1;
    } while (var_r8 < temp_r0);
}

void DWCi_MOV_WH_StateOutSetParentWEPKey(void *arg0) {
    if (M2C_FIELD(arg0, u16 *, 2) != 0) {
        target_0223fd4c();
        DWCi_MOV_WH_ChangeSysState(9);
        return;
    }
    if (DWCi_MOV_WH_StateInStartParent() != 0) {
        return;
    }
    DWCi_MOV_WH_ChangeSysState(9);
}

void window_taskEnd(s32 arg0) {
    M2C_FIELD(target_022557bc, u8 *, 0x1D) = (u8) (M2C_FIELD(target_022557bc, u8 *, 0x1D) + 1);
    if ((u32) M2C_FIELD(target_022557bc, u8 *, 0x1D) < 8U) {
        return;
    }
    DWCi_TSKlChangeFunc(arg0, window_taskEnd1);
}

void MBPi_CheckAllReboot(void) {
    if ((M2C_FIELD(target_022557c0, u16 *, 0) == 4) && (M2C_FIELD(target_022557c0, u16 *, 2) == M2C_FIELD(target_022557c0, u16 *, 0xC))) {
        HaltIfNotInitializedLocked();
    }
}

void window_taskEnd2(s32 arg0) {
    M2C_FIELD(target_022557bc, s8 *, 0x1A) = (s8) (M2C_FIELD(target_022557bc, s8 *, 0x1A) + 1);
    SetBlendFadeBrightness(0x04000050, M2C_FIELD(target_022557bc, s8 *, 0x1A));
    if ((s32) M2C_FIELD(target_022557bc, s8 *, 0x1A) < 0) {
        return;
    }
    DWCi_TSKlChangeFunc(arg0, window_taskEnd3);
}

void DWCi_MOV_WH_StateOutSetParentParam(void *arg0) {
    if (M2C_FIELD(arg0, u16 *, 2) != 0) {
        target_0223fd4c();
        DWCi_MOV_WH_ChangeSysState(9);
        return;
    }
    if (M2C_FIELD(M2C_FIELD(&target_022557c4, void **, 4), s32 *, 0x13AC) != 0) {
        if (DWCi_MOV_WH_StateInSetParentWEPKey() != 0) {
            return;
        }
        DWCi_MOV_WH_ChangeSysState(9);
        return;
    }
    if (DWCi_MOV_WH_StateInStartParent() != 0) {
        return;
    }
    DWCi_MOV_WH_ChangeSysState(9);
}

s32 DWCi_MOV_WH_StateInSetParentParam(void) {
    DWCi_MOV_WH_ChangeSysState(3);
    if (WM_SetParentParameter(target_0223fdb0, M2C_FIELD(&target_022557c4, s32 *, 4)) == 2) {
        return 1;
    }
    target_0223fd4c();
    DWCi_MOV_WH_ChangeSysState(9);
    return 0;
}

void ov030_0223fc94_usa_m2c(u16 *arg0) {
    M2C_FIELD(&target_022557c4, u16 **, 4) = arg0;
    M2C_FIELD(arg0, s32 *, 0x40) = 0;
    M2C_FIELD(M2C_FIELD(&target_022557c4, u16 **, 4), s32 *, 0x13A8) = 0;
    M2C_FIELD(M2C_FIELD(&target_022557c4, u16 **, 4), s32 *, 0x13AC) = 0;
    M2C_FIELD(M2C_FIELD(&target_022557c4, u16 **, 4), s32 *, 0x13B0) = 0;
}

void DWCi_MOV_WH_SetError(s32 arg0) {
    if ((u32) (M2C_FIELD(M2C_FIELD(&target_022557c4, void **, 4), s32 *, 0x40) - 9) > 1U) {
        M2C_FIELD(M2C_FIELD(&target_022557c4, void **, 4), s32 *, 0x54) = arg0;
    }
}

