/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gsUdpUnrecognizedMsgCB main_020543c4_usa_m2c_stackargs_sweep_sp2p4_natural
#define gsUdpEngineGetEngine target_02053db0
/* NAMES END */

typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

M2C_UNK * gsUdpEngineGetEngine(void);

s32 gsUdpUnrecognizedMsgCB(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    M2C_UNK outgoing_0;
    s32 (*temp_lr)(s32, s32, s32, s32, M2C_UNK);
    s32 *temp_r0;
    s32 var_r0;

    temp_r0 = gsUdpEngineGetEngine();
    temp_lr = M2C_FIELD(temp_r0, s32 (**)(s32, s32, s32, s32, M2C_UNK), 0x28);
    if (temp_lr != NULL) {
        outgoing_0 = M2C_FIELD(temp_r0, s32 *, 0x2C);
        if (temp_lr(arg1, arg2, arg3, arg4, outgoing_0) != 0) {
            var_r0 = 1;
        } else {
            var_r0 = 0;
        }
        return var_r0;
    }
    return 0;
}

