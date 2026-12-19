/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Gdb_Printf target_0224b108
#define sakeSetGame target_02076540
#define sakeSetProfile target_02076574
#define DWCi_SetError target_02215b6c
#define str_DWCi_GetLoginTicket_failed target_022522d4
#define str_sakeStartup_failed_d target_022522f4
#define sakeStartup target_020764d8
/* NAMES END */

typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

M2C_UNK target_02051628();
M2C_UNK sakeSetGame();
M2C_UNK sakeSetProfile();
M2C_UNK DWCi_SetError();
M2C_UNK target_02222750();
M2C_UNK Gdb_Printf();
M2C_UNK target_0224b220();
extern M2C_UNK target_021ccdd4;
extern M2C_UNK target_021cced4;
extern M2C_UNK str_DWCi_GetLoginTicket_failed;
extern M2C_UNK str_sakeStartup_failed_d;
extern s32 target_022568b0;
s32 sakeStartup();
s32 target_02218e24();
s32 target_0224b8b4();
s32 target_0224b8cc();

s32 ov030_0224a894_usa_m2c_sweep_sp2p4_frame_1c(M2C_UNK arg0, void *arg1) {
    struct {
        M2C_UNK sp0;
        u8 pad_4[24];
    } frame;

    s32 temp_r0;

    if (M2C_FIELD(&target_022568b0, s32 *, 4) != 0) {
        return 0x12;
    }
    if (target_02218e24(&frame.sp0) == 0) {
        Gdb_Printf(0xE1, &str_DWCi_GetLoginTicket_failed);
        DWCi_SetError(8, target_0224b8b4(1, 4));
        return 4;
    }
    target_02051628();
    temp_r0 = sakeStartup(&target_022568b0);
    if (temp_r0 != 0) {
        Gdb_Printf(0xED, &str_sakeStartup_failed_d, temp_r0);
        target_0224b220();
        return target_0224b8cc(temp_r0);
    }
    sakeSetGame(M2C_FIELD(&target_022568b0, s32 *, 0), &target_021ccdd4, arg0, &target_021cced4);
    sakeSetProfile(M2C_FIELD(&target_022568b0, s32 *, 0), M2C_FIELD(arg1, s32 *, 0x1C), &frame.sp0);
    target_02222750(0);
    M2C_FIELD(&target_022568b0, s32 *, 4) = 1;
    M2C_FIELD(&target_022568b0, s32 *, 0xC) = 0;
    M2C_FIELD(&target_022568b0, s32 *, 8) = 0;
    return 0;
}

