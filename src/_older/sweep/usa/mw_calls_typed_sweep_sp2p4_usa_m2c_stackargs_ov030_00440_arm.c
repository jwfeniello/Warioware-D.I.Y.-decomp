/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GHTTPProgressCallback ov030_02222870_usa_m2c_stackargs_sweep_sp2p4_natural
/* NAMES END */

typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

void GHTTPProgressCallback(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, void *arg5, void *arg6) {
    M2C_UNK outgoing_4;
    M2C_UNK outgoing_0;
    M2C_UNK (*temp_lr)(s32, s32, s32, s32, M2C_UNK, M2C_UNK);

    temp_lr = M2C_FIELD(arg6, M2C_UNK (**)(s32, s32, s32, s32, M2C_UNK, M2C_UNK), 8);
    if (temp_lr == NULL) {
        return;
    }
    outgoing_0 = arg5;
    outgoing_4 = M2C_FIELD(arg6, s32 *, 0);
    temp_lr(arg1, arg2, arg3, arg4, outgoing_0, outgoing_4);
}

