/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define strncmp target_020ab684
#define ProcessGetPid target_0206acec
#define str_getpidr_020c5ac4 target_020c5ac4
#define CanReceiveOnSocket target_02050380
#define ProcessPlayerAuth target_0206ac3c
#define ProcessGetData target_0206ad78
#define str_pauthr_020c5ab8 target_020c5ab8
#define str_getpdr_020c5ad0 target_020c5ad0
#define str_setpdr_020c5adc target_020c5adc
#define gsimalloc target_020511fc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 CanReceiveOnSocket();
 ProcessPlayerAuth();
 ProcessGetPid();
 ProcessGetData();
 target_0206ae5c();
extern M2C_UNK str_pauthr_020c5ab8;
extern M2C_UNK str_getpidr_020c5ac4;
extern M2C_UNK str_getpdr_020c5ad0;
extern M2C_UNK str_setpdr_020c5adc;
extern s8 *target_020c5a00;
s32 gsimalloc();
s32 strncmp();

s32 main_0206b8f0_usa_m2c(void *arg0, s32 arg1) {
    s32 temp_r0;

    temp_r0 = gsimalloc(arg1);
    M2C_FIELD(arg0, s32 *, 0) = temp_r0;
    if (temp_r0 == 0) {
        return 0;
    }
    M2C_FIELD(arg0, s32 *, 4) = arg1;
    return 1;
}

s32 main_0206a8a0_usa_m2c(void) {
    if (M2C_FIELD(&target_020c5a00, s32 *, 4) != -1) {
        return 1;
    }
    return 0;
}

void main_0206aef4_usa_m2c(s8 *arg0, s32 arg1) {
    *(arg0 + arg1) = 0;
    if (strncmp(arg0, &str_pauthr_020c5ab8, 8) == 0) {
        ProcessPlayerAuth(arg0, arg1);
        return;
    }
    if (strncmp(arg0, &str_getpidr_020c5ac4, 9) == 0) {
        ProcessGetPid(arg0, arg1);
        return;
    }
    if (strncmp(arg0, &str_getpidr_020c5ac4, 9) == 0) {
        ProcessGetPid(arg0, arg1);
        return;
    }
    if (strncmp(arg0, &str_getpdr_020c5ad0, 8) == 0) {
        ProcessGetData(arg0, arg1);
        return;
    }
    if (strncmp(arg0, &str_setpdr_020c5adc, 8) != 0) {
        return;
    }
    target_0206ae5c(arg0, arg1);
}

void main_0206ab44_usa_m2c(void) {
    CanReceiveOnSocket();
}

