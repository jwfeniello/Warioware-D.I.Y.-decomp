/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MarkChannelRequestDone main_0201cf28_usa_m2c_flowtables_sweep_sp2p4_loop0_s
#define MarkChannelRequestBit main_0201cf74_usa_m2c_flowtables_sweep_sp2p4_loop0_s
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

void MarkChannelRequestDone(s32 arg0, s32 arg1, s32 arg2) {
    u32 var_lr;
    void *temp_ip;

    var_lr = 0;
    while (var_lr < 0x10U) {
        temp_ip = M2C_FIELD((arg0 + (var_lr * 4)), void **, 0x16D4);
        if ((temp_ip != NULL) && (arg1 == M2C_FIELD(temp_ip, s32 *, 0x2C)) && (arg2 == M2C_FIELD(temp_ip, s32 *, 0x30))) {
            M2C_FIELD(temp_ip, s8 *, 0x34) = 1;
            return;
        }
        var_lr += 1;
    }
    return;
}

void MarkChannelRequestBit(s32 arg0, s32 arg1, s32 arg2) {
    u32 var_lr;
    void *temp_ip;

    var_lr = 0;
    while (var_lr < 0x10U) {
        temp_ip = M2C_FIELD((arg0 + (var_lr * 4)), void **, 0x16D4);
        if ((temp_ip != NULL) && (arg1 == M2C_FIELD(temp_ip, s32 *, 0x2C)) && (arg2 == M2C_FIELD(temp_ip, s32 *, 0x30))) {
            M2C_FIELD(temp_ip, s32 *, 0x24) = (s32) (M2C_FIELD(temp_ip, s32 *, 0x24) | (1 << arg1));
            return;
        }
        var_lr += 1;
    }
    return;
}

