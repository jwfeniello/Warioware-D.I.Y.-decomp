/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define current_time target_02050664
#define NNCancel target_02070544
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

extern s32 target_0206fcb0();
u32 current_time();
void NNCancel();

void main_0206fe04_usa_refined(void *arg0, s32 arg1, s32 arg2, void *arg3) {
    u32 var_ip;
    u8 temp_r0;
    u8 temp_r2;
    void *var_lr;
    void *var_r3;

    var_r3 = arg3;
    M2C_FIELD(arg0, s32 *, 0x44) = arg1;
    M2C_FIELD(arg0, s32 *, 0x48) = arg2;
    if (var_r3 != NULL) {
        var_lr = arg0 + 0x4C;
        var_ip = 4;
        do {
            temp_r2 = M2C_FIELD(var_r3, u8 *, 0);
            temp_r0 = M2C_FIELD(var_r3, u8 *, 1);
            var_r3 += 2;
            var_ip -= 1;
            M2C_FIELD(var_lr, u8 *, 0) = temp_r2;
            M2C_FIELD(var_lr, u8 *, 1) = temp_r0;
            var_lr += 2;
        } while (var_ip != 0);
    }
    if ((u32) (arg1 - 1) <= 1U) {
        M2C_FIELD(arg0, s32 *, 0x10) = 3;
        M2C_FIELD(arg0, M2C_UNK (**)(s32, s32, void *, s32), 0x3C)(M2C_FIELD(arg0, s32 *, 0x44), M2C_FIELD(arg0, s32 *, 0x48), arg0 + 0x4C, M2C_FIELD(arg0, s32 *, 0x40));
        NNCancel(M2C_FIELD(arg0, s32 *, 8));
        return;
    }
    target_0206fcb0(arg0);
    M2C_FIELD(arg0, s32 *, 0x10) = 5;
    M2C_FIELD(arg0, s32 *, 0x2C) = (s32) (current_time() + 0x3E8);
    M2C_FIELD(arg0, s32 *, 0x24) = 0;
    M2C_FIELD(arg0, s32 *, 0x28) = 5;
}

