/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define aoss_RecvMessage ov030_02223d38_usa_m2c_sweep_sp2p4_byte
#define aoss_AstsSetInitRes target_02223dd9
#define aoss_AstsSetSecureRes target_02223eb5
#define aoss_AstsRestartRes target_02223f8d
#define aoss_DecodePacket target_02224031
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 target_02224fc1();
s32 aoss_AstsSetInitRes();
s32 aoss_AstsSetSecureRes();
s32 aoss_AstsRestartRes();
s32 aoss_DecodePacket();

s32 aoss_RecvMessage(s32 arg0, void *arg1, s32 *arg2, u8 *arg3) {
    u8 *sp0;
    s32 var_r5;
    u32 temp_r0;
    void *temp_r7;

    var_r5 = arg0;
    sp0 = arg3;
    temp_r7 = ((void *)arg1) + 0xC;
    if (target_02224fc1(M2C_FIELD(arg1, u16 *, 0xC)) < 1U) {
        *arg2 += 1;
        return var_r5;
    }
    if (M2C_FIELD(temp_r7, u8 *, 0xF) != 0x11) {
        *arg2 += 1;
        return var_r5;
    }
    if (aoss_DecodePacket(((void *)arg1) + 0xC) > 0) {
        *arg2 += 1;
        return var_r5;
    }
    temp_r0 = target_02224fc1(M2C_FIELD(temp_r7, u16 *, 6));
    switch (temp_r0) {
    case 0x1010:
        var_r5 = aoss_AstsSetInitRes(var_r5, arg1, arg2, sp0);
        break;
    case 0x2010:
        var_r5 = aoss_AstsSetSecureRes(var_r5, arg1, arg2, sp0);
        break;
    case 0x3010:
        var_r5 = aoss_AstsRestartRes(var_r5, arg1, arg2, sp0);
        break;
    }
    return var_r5;
}

