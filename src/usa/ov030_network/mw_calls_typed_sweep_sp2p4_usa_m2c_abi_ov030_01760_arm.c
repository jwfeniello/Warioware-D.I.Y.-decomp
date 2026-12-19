/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Gdb_Printf target_0224b108
#define str_not_initialized target_02252310
#define str_in_dwc_error_d target_022524c0
#define str_in_async_process target_022524d4
#define DWCi_IsError target_02215b50
#define DWC_GetLastError target_02215a14
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

extern M2C_UNK str_not_initialized;
extern M2C_UNK str_in_dwc_error_d;
extern M2C_UNK str_in_async_process;
extern s32 target_022568b0;
s32 DWCi_IsError();
u32 DWC_GetLastError();
void Gdb_Printf();

s32 ov030_0224b160_usa_m2c_abi_sweep_sp2p4_natural(u32 *arg0) {
    if (DWCi_IsError() != 0) {
        Gdb_Printf(0x422, &str_in_dwc_error_d, DWC_GetLastError(0));
        if (arg0 != NULL) {
            *arg0 = 0x16;
        }
        return 1;
    }
    switch (M2C_FIELD(&target_022568b0, s32 *, 4)) {
    case 0:
        Gdb_Printf(0x429, &str_not_initialized);
        if (arg0 != NULL) {
            *arg0 = 0x13;
        }
        return 1;
    case 2:
        Gdb_Printf(0x42E, &str_in_async_process);
        if (arg0 != NULL) {
            *arg0 = 0x14;
        }
        return 1;
    default:
        return 0;
    }
}

