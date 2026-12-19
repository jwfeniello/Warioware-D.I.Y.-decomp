/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Gdb_Printf target_0224b108
#define DWCi_SetError target_02215b6c
#define str_DWCGdbError_d target_022526e8
#define str_DWCGdbAsyncResult_d target_022526fc
#define str_file_download_failed_d target_022526cc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 DWCi_SetError();
 Gdb_Printf();
extern M2C_UNK str_file_download_failed_d;
extern M2C_UNK str_DWCGdbError_d;
extern M2C_UNK str_DWCGdbAsyncResult_d;
extern s32 target_0224b778();
extern s32 target_0224b7d8();
extern s32 target_0224b8b4();
extern s32 target_0224b974();
extern s32 target_0224bab4();
extern s32 target_0224bb38();
extern s32 target_022568b0;

void ov030_0224b70c_usa_m2c(M2C_UNK arg0, M2C_UNK arg1, s32 arg2, M2C_UNK arg3) {
    if (arg2 != 0) {
        Gdb_Printf(0x4FD, &str_file_download_failed_d);
        M2C_FIELD(&target_022568b0, s32 *, 4) = 1;
        M2C_FIELD(&target_022568b0, s32 *, 8) = 0;
        M2C_FIELD(&target_022568b0, s32 *, 0xC) = 0x1D;
        return;
    }
    M2C_FIELD(&target_022568b0, s32 *, 4) = 1;
    M2C_FIELD(&target_022568b0, s32 *, 8) = 0;
    M2C_FIELD(&target_022568b0, s32 *, 0xC) = 1;
    M2C_FIELD(&target_022568b0, M2C_UNK (**)(M2C_UNK, M2C_UNK, M2C_UNK), 0x14)(arg0, arg1, arg3);
}

u32 ov030_0224bbac_usa_m2c(u32 arg0, u32 arg1) {
    s32 sp0;
    u32 temp_r0;

    temp_r0 = target_0224bab4(arg1, &sp0);
    if (temp_r0 != 1) {
        Gdb_Printf(0x5E3, &str_DWCGdbAsyncResult_d, temp_r0);
        DWCi_SetError(sp0, target_0224bb38(arg0, temp_r0));
    }
    return temp_r0;
}

u32 ov030_0224b920_usa_m2c(s32 arg0, u32 arg1) {
    s32 sp0;
    u32 temp_r0;

    temp_r0 = target_0224b7d8(arg1, &sp0);
    if (temp_r0 != 0) {
        Gdb_Printf(0x569, &str_DWCGdbError_d, temp_r0);
        DWCi_SetError(sp0, target_0224b8b4(arg0, temp_r0));
    }
    return temp_r0;
}

void ov030_0224bc04_usa_m2c(s32 arg0) {
    M2C_FIELD(&target_022568b0, s32 *, 4) = 2;
    M2C_FIELD(&target_022568b0, s32 *, 8) = arg0;
    M2C_FIELD(&target_022568b0, s32 *, 0xC) = 0;
}

u32 ov030_0224bb54_usa_m2c(u32 arg0, u32 arg1) {
    s32 sp0;
    u32 temp_r0;

    temp_r0 = target_0224b974(arg1, &sp0);
    if (temp_r0 != 1) {
        Gdb_Printf(0x5D3, &str_DWCGdbAsyncResult_d, temp_r0);
        DWCi_SetError(sp0, target_0224bb38(arg0, temp_r0));
    }
    return temp_r0;
}

u32 ov030_0224b8cc_usa_m2c(u32 arg0) {
    s32 sp0;
    u32 temp_r0;

    temp_r0 = target_0224b778(arg0, &sp0);
    if (temp_r0 != 0) {
        Gdb_Printf(0x559, &str_DWCGdbError_d, temp_r0);
        DWCi_SetError(sp0, target_0224b8b4(1, temp_r0));
    }
    return temp_r0;
}

