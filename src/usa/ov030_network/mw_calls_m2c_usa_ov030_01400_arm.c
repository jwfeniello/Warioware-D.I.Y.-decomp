/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_MOV_WH_StateInStartParentKeyShare ov030_02240250_usa_m2c
#define DWCi_MOV_WH_StateInStartParent ov030_0223feb8_usa_m2c
#define DWCi_MOV_WH_StateInEndParentKeyShare ov030_0224028c_usa_m2c
#define WHi_MeasureChannel ov030_022407b0_usa_m2c
#define DWCi_MOV_WH_StateInInitialize ov030_022409c8_usa_m2c
#define DWCi_MOV_WH_IndicateHandler ov030_022409a8_usa_m2c
#define DWCi_MOV_WH_SetJudgeAcceptFunc ov030_02240bdc_usa_m2c
#define DWCi_MOV_WH_Reset ov030_02240cc0_usa_m2c
#define DWCi_MOV_WH_GetSharedDataAdr ov030_02240bf0_usa_m2c
#define DWCi_MOV_WH_StateOutInitialize ov030_02240a14_usa_m2c
#define DWCi_MOV_WH_ChangeSysState target_0223fcd0
#define DWCi_MOV_WH_SetError target_0223fd4c
#define HaltForever target_02094ec0
#define WM_GetSharedDataAddress target_020a0788
#define WM_MeasureChannel target_020a0a8c
#define DWCi_MOV_WH_Finalize target_02240cdc
#define WM_SetIndCallback target_0209e740
#define CallWithZeroFlag3 target_0209ef90
#define WM_End target_0209f050
#define WM_StartParent target_0209f218
#define SendRequestDefault target_020a080c
#define TailCall_0209fee0 target_020a0828
#define DWCi_MOV_WH_StateOutStartParent target_0223ff1c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 HaltForever();
 WM_GetSharedDataAddress();
 WM_MeasureChannel();
 DWCi_MOV_WH_ChangeSysState();
 DWCi_MOV_WH_SetError();
 DWCi_MOV_WH_Finalize();
extern M2C_UNK (*target_022557c4)(M2C_UNK, M2C_UNK *, u16, u16);
extern s32 target_0224049c();
s32 WM_SetIndCallback();
s32 CallWithZeroFlag3();
s32 WM_End();
s32 WM_StartParent();
s32 SendRequestDefault();
s32 TailCall_0209fee0();
s32 target_02240440();
void DWCi_MOV_WH_StateOutStartParent();
void target_02240500();
void target_022409a8();
void target_02240a14();

void ov030_02240368_usa_m2c(void *arg0) {
    if (M2C_FIELD(arg0, u16 *, 2) != 0) {
        DWCi_MOV_WH_SetError();
        return;
    }
    DWCi_MOV_WH_ChangeSysState(1);
}

void ov030_02240528_usa_m2c(s32 arg0) {
    M2C_FIELD(M2C_FIELD(&target_022557c4, void **, 4), s32 *, 8) = arg0;
}

s32 ov030_02240550_usa_m2c(void) {
    return M2C_FIELD(M2C_FIELD(&target_022557c4, void **, 4), s32 *, 0x40);
}

void ov030_02240478_usa_m2c(void *arg0) {
    if (M2C_FIELD(arg0, u16 *, 2) != 0) {
        DWCi_MOV_WH_SetError();
        return;
    }
    DWCi_MOV_WH_ChangeSysState(1);
}

void ov030_02240500_usa_m2c(void *arg0) {
    if (M2C_FIELD(arg0, u16 *, 2) != 0) {
        DWCi_MOV_WH_ChangeSysState(0xA);
        return;
    }
    DWCi_MOV_WH_ChangeSysState(0);
}

u16 ov030_0224053c_usa_m2c(void) {
    return M2C_FIELD(M2C_FIELD(&target_022557c4, void **, 4), u16 *, 0x52);
}

s32 DWCi_MOV_WH_StateInStartParentKeyShare(void) {
    DWCi_MOV_WH_ChangeSysState(6);
    if (SendRequestDefault(M2C_FIELD(&target_022557c4, s32 *, 4) + 0x1E00, 0xD) == 2) {
        return 1;
    }
    DWCi_MOV_WH_SetError();
    return 0;
}

s32 DWCi_MOV_WH_StateInStartParent(void) {
    if ((u32) (M2C_FIELD(M2C_FIELD(&target_022557c4, void **, 4), s32 *, 0x40) - 4) <= 2U) {
        return 1;
    }
    if (WM_StartParent(DWCi_MOV_WH_StateOutStartParent) != 2) {
        DWCi_MOV_WH_SetError();
        return 0;
    }
    M2C_FIELD(M2C_FIELD(&target_022557c4, void **, 4), s16 *, 0x50) = 0;
    M2C_FIELD(M2C_FIELD(&target_022557c4, void **, 4), s16 *, 0x52) = 1;
    return 1;
}

void ov030_022404cc_usa_m2c(void *arg0) {
    if (M2C_FIELD(arg0, u16 *, 2) != 0) {
        DWCi_MOV_WH_ChangeSysState(9);
        DWCi_MOV_WH_SetError(M2C_FIELD(arg0, u16 *, 2));
        return;
    }
    DWCi_MOV_WH_ChangeSysState(1);
}

s32 DWCi_MOV_WH_StateInEndParentKeyShare(void) {
    if (TailCall_0209fee0(M2C_FIELD(&target_022557c4, s32 *, 4) + 0x1E00) == 2) {
        return 1;
    }
    DWCi_MOV_WH_SetError();
    return 0;
}

void ov030_0224040c_usa_m2c(void *arg0) {
    if (M2C_FIELD(arg0, u16 *, 2) != 0) {
        DWCi_MOV_WH_SetError();
        DWCi_MOV_WH_Finalize();
        return;
    }
    if (target_02240440() != 0) {
        return;
    }
    DWCi_MOV_WH_ChangeSysState(9);
}

void WHi_MeasureChannel(void (*arg0)(void *), u16 arg1) {
    WM_MeasureChannel(arg0, 3, 0x11, arg1, 0x1E);
}

s32 DWCi_MOV_WH_StateInInitialize(void) {
    DWCi_MOV_WH_ChangeSysState(3);
    if (CallWithZeroFlag3(M2C_FIELD(&target_022557c4, s32 *, 4) + 0x80, target_02240a14, 2) == 2) {
        return 1;
    }
    DWCi_MOV_WH_SetError();
    DWCi_MOV_WH_ChangeSysState(0xA);
    return 0;
}

void DWCi_MOV_WH_IndicateHandler(void *arg0) {
    if (M2C_FIELD(arg0, u16 *, 2) != 8) {
        return;
    }
    DWCi_MOV_WH_ChangeSysState(9);
    HaltForever();
}

void DWCi_MOV_WH_SetJudgeAcceptFunc(s32 arg0) {
    M2C_FIELD(M2C_FIELD(&target_022557c4, void **, 4), s32 *, 0x4C) = arg0;
}

void DWCi_MOV_WH_Reset(void) {
    if (target_0224049c() != 0) {
        return;
    }
    DWCi_MOV_WH_ChangeSysState(0xA);
}

s32 ov030_02240de4_usa_m2c(void) {
    if (M2C_FIELD(M2C_FIELD(&target_022557c4, void **, 4), s32 *, 0x40) != 1) {
        HaltForever();
    }
    DWCi_MOV_WH_ChangeSysState(3);
    if (WM_End(target_02240500) == 2) {
        return 1;
    }
    DWCi_MOV_WH_ChangeSysState(9);
    return 0;
}

void DWCi_MOV_WH_GetSharedDataAdr(M2C_UNK arg0) {
    WM_GetSharedDataAddress(M2C_FIELD(&target_022557c4, s32 *, 4) + 0x13E0, M2C_FIELD(&target_022557c4, s32 *, 4) + 0x1C00, arg0);
}

void DWCi_MOV_WH_StateOutInitialize(void *arg0) {
    if (M2C_FIELD(arg0, u16 *, 2) != 0) {
        DWCi_MOV_WH_SetError();
        DWCi_MOV_WH_ChangeSysState(0xA);
        return;
    }
    if (WM_SetIndCallback(target_022409a8) != 0) {
        DWCi_MOV_WH_SetError();
        DWCi_MOV_WH_ChangeSysState(0xA);
        return;
    }
    DWCi_MOV_WH_ChangeSysState(1);
}

