/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gpiSendGetInfo main_020648a0_usa_m2c_sweep_sp2p4_byte
#define gpiAppendStringToBuffer target_02060b9c
#define gpiAppendIntToBuffer target_02060bcc
#define str_profileid_020c50c4 target_020c50c4
#define str_final_020c51fc target_020c51fc
#define str_getprofile_sesskey target_020c5344
#define gpiSendGetInfo_data_020c535c target_020c535c
/* NAMES END */

typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 gpiAppendStringToBuffer();
 gpiAppendIntToBuffer();
extern u8 str_profileid_020c50c4;
extern u8 str_final_020c51fc;
extern u8 str_getprofile_sesskey;
extern u8 gpiSendGetInfo_data_020c535c;

s32 gpiSendGetInfo(M2C_UNK **arg0, s32 arg1, s32 arg2) {
    M2C_UNK *temp_r4;

    temp_r4 = *arg0;
    gpiAppendStringToBuffer(arg0, ((void *)temp_r4) + 0x210, &str_getprofile_sesskey);
    gpiAppendIntToBuffer(arg0, ((void *)temp_r4) + 0x210, M2C_FIELD(temp_r4, s32 *, 0x198));
    gpiAppendStringToBuffer(arg0, ((void *)temp_r4) + 0x210, &str_profileid_020c50c4);
    gpiAppendIntToBuffer(arg0, ((void *)temp_r4) + 0x210, arg1);
    gpiAppendStringToBuffer(arg0, ((void *)temp_r4) + 0x210, &gpiSendGetInfo_data_020c535c);
    gpiAppendIntToBuffer(arg0, ((void *)temp_r4) + 0x210, arg2);
    gpiAppendStringToBuffer(arg0, ((void *)temp_r4) + 0x210, &str_final_020c51fc);
    return 0;
}

