/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_SetParam2_ ov030_0222de74_usa_m2c
#define DWCi_MOVlAdmitChild ov030_0222e1dc_usa_m2c
#define DWCi_MOVlEnd ov030_0222e14c_usa_m2c
#define DWCi_ChangeScene ov030_0222de28_usa_m2c
#define DWCi_SetParam_ ov030_0222de38_usa_m2c
#define OS_WaitVBlankIntr target_02094be8
#define HaltForever target_02094ec0
#define InitGame target_0222da90
#define main_initGraph target_0222db58
#define main_procEnd target_0222ddd0
#define DWCi_MOVStartDownloadandBootChild target_022410c8
#define DWCi_IPTlRead target_02243a0c
#define DWCi_TSKlAct target_02244ad0
#define DWCi_TSKlForm target_02244b80
#define DWCi_SceneInit target_0222e6fc
#define str_https_nas_nintendowifi_net_ac_02250ef0 target_02250ef0
#define AOSSi_Init target_02222e45
#define ATERMi_ApConfigEnd target_02229399
#define main_checkParam target_0222da14
#define move_taskEnd target_0222e16c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 OS_WaitVBlankIntr();
 HaltForever();
 target_0220fd68();
 InitGame();
 main_initGraph();
 main_procEnd();
 target_0222de28();
 target_0223d0e4();
 DWCi_MOVStartDownloadandBootChild();
 target_022438b4();
 target_022438d8();
 target_0224391c();
 DWCi_IPTlRead();
 target_0224406c();
 target_02244938();
 DWCi_TSKlAct();
 DWCi_TSKlForm();
M2C_UNK * target_0220fd78();
extern M2C_UNK DWCi_SceneInit;
extern M2C_UNK str_https_nas_nintendowifi_net_ac_02250ef0;
extern M2C_UNK target_022556c4;
extern u32 *target_022556ec;
extern u32 *target_022556f4;
extern u8 target_022556cc;
s32 AOSSi_Init();
s32 ATERMi_ApConfigEnd();
s32 main_checkParam();
void move_taskEnd();

void ov030_0222d960_usa_m2c(void) {
    target_0224391c();
}

u8 ov030_0222df08_usa_m2c(void) {
    if (M2C_FIELD(&target_022556cc, u8 *, 0) == 6) {
        return 0x38U;
    }
    if ((M2C_FIELD(&target_022556cc, u8 *, 0) == 1) && !(((u32) M2C_FIELD(&target_022556cc, u32 *, 8) >> 4) & 2)) {
        return 0x37U;
    }
    return (u8) (M2C_FIELD(&target_022556cc, u8 *, 0) + 0x31);
}

void ov030_0222df84_usa_m2c(void) {
    target_022438d8(&target_022556ec);
}

void DWCi_SetParam2_(s32 arg0, s32 arg1) {
    M2C_FIELD(&target_022556cc, s32 *, 0x18) = arg0;
    M2C_FIELD(&target_022556cc, s32 *, 0x1C) = arg1;
}

void DWCi_MOVlAdmitChild(void) {
    DWCi_MOVStartDownloadandBootChild();
}

void ov030_0222e50c_usa_m2c(void) {
    if (ATERMi_ApConfigEnd() != 1) {
        HaltForever();
    }
    target_022438d8(&target_022556f4);
}

void ov030_0222d950_usa_m2c(s32 arg0) {
    target_022438b4(arg0, 0x20);
}

s32 ov030_0222d8f0_usa_m2c(void) {
    u8 temp_r0;

    if (AOSSi_Init(M2C_FIELD(&target_022556c4, void **, 4)) == 0) {
        M2C_FIELD(&target_022556c4, s8 *, 0) = 1;
        return 1;
    }
    temp_r0 = M2C_FIELD(M2C_FIELD(&target_022556c4, void **, 4), u8 *, 0x116);
    if ((temp_r0 == 1) || ((u32) (u8) (temp_r0 + 0xFD) <= 2U)) {
        return 0;
    }
    return 2;
}

void DWCi_MOVlEnd(void) {
    DWCi_TSKlForm(0, move_taskEnd, 0, 0x78);
}

s32 ov030_0222d96c_usa_m2c(s32 arg0, u8 arg1, u32 arg2) {
    M2C_UNK *temp_r6;

    M2C_FIELD(&target_022556cc, s32 *, 4) = arg0;
    if (main_checkParam(arg1, arg2) == 0) {
        return -1;
    }
    temp_r6 = target_0220fd78();
    target_0220fd68(&str_https_nas_nintendowifi_net_ac_02250ef0);
    M2C_FIELD(&target_022556cc, u8 *, 1) = 0U;
    InitGame();
    main_initGraph();
    target_0223d0e4();
    target_0222de28(&DWCi_SceneInit);
    do {
        DWCi_IPTlRead();
        M2C_FIELD(&target_022556cc, M2C_UNK (**)(), 0xC)();
        DWCi_TSKlAct(0);
        target_0224406c();
        target_02244938();
        OS_WaitVBlankIntr();
    } while (M2C_FIELD(&target_022556cc, u8 *, 1) == 0);
    main_procEnd();
    target_0220fd68(temp_r6);
    return 0;
}

void DWCi_ChangeScene(M2C_UNK *arg0) {
    M2C_FIELD(&target_022556cc, M2C_UNK **, 0xC) = arg0;
}

u32 ov030_0222dec0_usa_m2c(void) {
    return (u32) (M2C_FIELD(&target_022556cc, s32 *, 8) << 0x1C) >> 0x1C;
}

s32 ov030_0222ded8_usa_m2c(s32 arg0) {
    if (arg0 & ((u32) M2C_FIELD(&target_022556cc, u32 *, 8) >> 4)) {
        return 1;
    }
    return 0;
}

void DWCi_SetParam_(s32 arg0, s32 arg1) {
    M2C_FIELD(&target_022556cc, s32 *, 0x10) = arg0;
    M2C_FIELD(&target_022556cc, s32 *, 0x14) = arg1;
}

