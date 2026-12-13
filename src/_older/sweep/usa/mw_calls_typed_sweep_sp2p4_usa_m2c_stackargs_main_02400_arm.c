
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

extern u8 target_020c4500;
extern u8 target_020c4504;
extern u8 target_020c4518;
extern u8 target_020c455c;
extern u8 target_020c4568;
s32 target_020501f4(s32);
s32 target_02050204(s32, s32 *, s32 *, s32 *);
s32 target_020505d0(void *);
void target_020574bc(void *, u8 *, u8 *);

u8 * main_0205a75c_usa_m2c_stackargs_sweep_sp2p4_natural(void *arg0) {
    void *temp_r1;

    temp_r1 = M2C_FIELD(arg0, void **, 0x160);
    if (temp_r1 == NULL) {
        return &target_020c4500;
    }
    if (M2C_FIELD(temp_r1, s32 *, 0x14) != 0) {
        return &target_020c4504;
    }
    if (M2C_FIELD(temp_r1, s32 *, 0xC) != 0) {
        return &target_020c4518;
    }
    if (M2C_FIELD(temp_r1, s32 *, 0x10) != 0) {
        return &target_020c455c;
    }
    return &target_020c4568;
}

void main_0205bfe0_usa_m2c_stackargs_sweep_sp2p4_natural(void *arg0) {
    s32 temp_r0;

    temp_r0 = target_020505d0(M2C_FIELD(arg0, void **, 0x1B0));
    M2C_FIELD(arg0, s32 *, 0x1C) = temp_r0;
    if (temp_r0 == -1) {
        M2C_FIELD(arg0, void **, 0x1B0) = NULL;
        M2C_FIELD(arg0, s32 *, 0x120) = 1;
        M2C_FIELD(arg0, s32 *, 0x3C) = 4;
        return;
    }
    if (temp_r0 == 0) {
        M2C_FIELD(arg0, s32 *, 0x10) = 2;
        target_020574bc(arg0, NULL, NULL);
        return;
    }
    M2C_FIELD(arg0, void **, 0x1B0) = NULL;
    M2C_FIELD(arg0, s32 *, 0x10) = 3;
    target_020574bc(arg0, NULL, NULL);
}

void main_0205c7e8_usa_m2c_stackargs_sweep_sp2p4_natural(void *arg0) {
    s32 sp4;
    s32 sp0;
    s32 temp_r0;
    s32 var_r0;

    temp_r0 = target_02050204(M2C_FIELD(arg0, s32 *, 0x4C), &sp4, NULL, &sp0);
    if ((temp_r0 == -1) || ((temp_r0 == 1) && (sp0 != 0))) {
        M2C_FIELD(arg0, s32 *, 0x120) = 1;
        M2C_FIELD(arg0, s32 *, 0x3C) = 5;
        if (temp_r0 != -1) {
            var_r0 = 0;
        } else {
            var_r0 = target_020501f4(M2C_FIELD(arg0, s32 *, 0x4C));
        }
        M2C_FIELD(arg0, s32 *, 0x50) = var_r0;
        return;
    }
    if (temp_r0 != 1) {
        return;
    }
    if (sp4 == 0) {
        return;
    }
    M2C_FIELD(arg0, s32 *, 0x10) = 8;
    target_020574bc(arg0, NULL, NULL);
}

