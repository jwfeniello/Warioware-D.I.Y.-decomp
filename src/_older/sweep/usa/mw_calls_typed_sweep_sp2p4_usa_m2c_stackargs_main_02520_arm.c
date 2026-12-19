/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gpiPeerAcceptedCallback main_02066b30_usa_m2c_stackargs_sweep_sp2p4_natural
#define gpiPeerAddOp main_02066b64_usa_m2c_stackargs_sweep_sp2p4_natural
#define gpiGetPeerByAddr target_02066524
/* NAMES END */

typedef int s32;
typedef short s16;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

s32 * gpiGetPeerByAddr(void **, s32, s16);

void gpiPeerAcceptedCallback(s32 arg0, s16 arg1, s32 arg2, void **arg3, void **arg4) {
    s32 *temp_r0;

    temp_r0 = gpiGetPeerByAddr(arg4, arg0, arg1);
    if ((temp_r0 != NULL) && (arg3 != NULL)) {
        *temp_r0 = 0x6A;
    }
}

void gpiPeerAddOp(void *arg0, void *arg1) {
    void *temp_r2;
    void *temp_r3;

    if ((arg0 != NULL) && (arg1 != NULL)) {
        if (M2C_FIELD(arg0, void **, 0x40) == NULL) {
            M2C_FIELD(arg0, void **, 0x44) = arg1;
            M2C_FIELD(arg0, void **, 0x48) = arg1;
            M2C_FIELD(arg0, void **, 0x40) = arg1;
            return;
        }
        temp_r3 = M2C_FIELD(arg0, void **, 0x48);
        temp_r2 = M2C_FIELD(arg0, void **, 0x44);
        if (temp_r2 == temp_r3) {
            M2C_FIELD(temp_r2, void **, 0xC) = arg1;
            M2C_FIELD(arg0, void **, 0x48) = arg1;
            return;
        }
        M2C_FIELD(temp_r3, void **, 0xC) = arg1;
        M2C_FIELD(arg0, void **, 0x48) = arg1;
    }
}

