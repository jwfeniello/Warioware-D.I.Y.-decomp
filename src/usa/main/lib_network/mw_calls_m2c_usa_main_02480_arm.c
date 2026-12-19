/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gpiStatusInfoKeyCompFunc main_02064d18_usa_m2c
#define gpiStatusInfoKeysDestroy main_02064cf4_usa_m2c
#define gpiAppendIntToBuffer target_02060bcc
#define str_final_020c51fc target_020c51fc
#define ArrayFree target_0204f7b8
#define gpiCallErrorCallback target_02061350
#define strcmp target_020ab570
#define str_The_server_has_refused_the_connection target_020c503c
#define str_updatepro_sesskey target_020c51d8
#define str_partnerid_020c51f0 target_020c51f0
#define str_updateui_sesskey target_020c5204
#define gpiCheckSocketConnect target_0206a028
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 ArrayFree();
 target_02060b9c();
 gpiAppendIntToBuffer();
 gpiCallErrorCallback();
 target_0206a23c();
 strcmp();
extern M2C_UNK str_The_server_has_refused_the_connection;
extern u8 str_updatepro_sesskey;
extern u8 str_partnerid_020c51f0;
extern u8 str_final_020c51fc;
extern u8 str_updateui_sesskey;
s32 gpiCheckSocketConnect();

void gpiStatusInfoKeyCompFunc(s32 *arg0, s32 *arg1) {
    strcmp(*arg0, *arg1);
}

s32 main_02063a80_usa_m2c(M2C_UNK **arg0, void *arg1) {
    M2C_UNK *temp_r4;

    temp_r4 = *arg0;
    if ((s32) M2C_FIELD(temp_r4, s32 *, 0x5E8) > 0) {
        target_02060b9c(arg0, arg1, &str_updatepro_sesskey);
        gpiAppendIntToBuffer(arg0, arg1, M2C_FIELD(temp_r4, s32 *, 0x198));
        target_02060b9c(arg0, arg1, M2C_FIELD(temp_r4, u8 **, 0x5E0));
        target_02060b9c(arg0, arg1, &str_partnerid_020c51f0);
        gpiAppendIntToBuffer(arg0, arg1, M2C_FIELD(temp_r4, s32 *, 0x1A4));
        target_02060b9c(arg0, arg1, &str_final_020c51fc);
        M2C_FIELD(temp_r4, s32 *, 0x5E8) = 0;
    }
    if ((s32) M2C_FIELD(temp_r4, s32 *, 0x5F8) > 0) {
        target_02060b9c(arg0, arg1, &str_updateui_sesskey);
        gpiAppendIntToBuffer(arg0, arg1, M2C_FIELD(temp_r4, s32 *, 0x198));
        target_02060b9c(arg0, arg1, M2C_FIELD(temp_r4, u8 **, 0x5F0));
        target_02060b9c(arg0, arg1, &str_final_020c51fc);
        M2C_FIELD(temp_r4, s32 *, 0x5F8) = 0;
    }
    return 0;
}

void gpiStatusInfoKeysDestroy(void **arg0) {
    void *temp_r4;

    temp_r4 = *arg0;
    if (M2C_FIELD(temp_r4, s32 *, 0x3B4) == 0) {
        return;
    }
    ArrayFree();
    M2C_FIELD(temp_r4, s32 *, 0x3B4) = 0;
}

s32 main_02062b18_usa_m2c(M2C_UNK **arg0) {
    s32 sp0;
    M2C_UNK *temp_r4;
    s32 temp_r0;

    temp_r4 = *arg0;
    temp_r0 = gpiCheckSocketConnect(arg0, M2C_FIELD(temp_r4, s32 *, 0x1F0), &sp0);
    if (temp_r0 != 0) {
        return temp_r0;
    }
    if (sp0 == 4) {
        target_0206a23c(arg0, 0x107, &str_The_server_has_refused_the_connection);
        gpiCallErrorCallback(arg0, 4, 1);
        return 4;
    }
    if (sp0 == 0) {
        return 0;
    }
    M2C_FIELD(temp_r4, s32 *, 0x1F4) = 2;
    return 0;
}

