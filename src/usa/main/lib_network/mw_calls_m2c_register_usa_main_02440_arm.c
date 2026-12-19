/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gpiAppendIntToBuffer target_02060bcc
#define str_authadd target_020c49fc
#define str_sesskey_020c4a08 target_020c4a08
#define str_fromprofileid target_020c4a14
#define str_sig_020c4a24 target_020c4a24
#define str_final_020c4a2c target_020c4a2c
/* NAMES END */

typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 target_02060b9c();
 gpiAppendIntToBuffer();
extern s8 str_authadd;
extern s8 str_sesskey_020c4a08;
extern s8 str_fromprofileid;
extern s8 str_sig_020c4a24;
extern s8 str_final_020c4a2c;

s32 main_0205ea88_usa_m2c_register(s8 **arg0, void *arg1) {
    s8 **var_r6;
    void *var_r5;
    s8 *var_r4;

    var_r6 = arg0;
    var_r4 = *var_r6;
    var_r5 = arg1;
    target_02060b9c(arg0, var_r4 + 0x210, &str_authadd);
    target_02060b9c(var_r6, var_r4 + 0x210, &str_sesskey_020c4a08);
    gpiAppendIntToBuffer(var_r6, var_r4 + 0x210, M2C_FIELD(var_r4, s32 *, 0x198));
    target_02060b9c(var_r6, var_r4 + 0x210, &str_fromprofileid);
    gpiAppendIntToBuffer(var_r6, var_r4 + 0x210, M2C_FIELD(var_r5, s32 *, 0));
    target_02060b9c(var_r6, var_r4 + 0x210, &str_sig_020c4a24);
    target_02060b9c(var_r6, var_r4 + 0x210, M2C_FIELD(var_r5, s8 **, 0x14));
    target_02060b9c(var_r6, var_r4 + 0x210, &str_final_020c4a2c);
    return 0;
}

