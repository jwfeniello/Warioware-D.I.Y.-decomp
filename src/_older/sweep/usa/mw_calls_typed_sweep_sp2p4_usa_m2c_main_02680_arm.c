
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 target_0206b974();
extern s32 target_0206dfc4();
extern s32 target_0206e0b8();

s32 main_0206e100_usa_m2c_sweep_sp2p4_byte(void *arg0, s32 arg1, s32 arg2) {
    s32 sp0;

    if (target_0206dfc4(arg0, 0U, arg2 + 7, &sp0) == 0) {
        return 0;
    }
    if (sp0 != 0) {
        return 1;
    }
    target_0206b974(((void *)arg0) + 0x50, arg1, arg2);
    if (target_0206e0b8(arg0) != 0) {
        return 1;
    }
    return 0;
}

s32 main_0206e174_usa_m2c_sweep_sp2p4_byte(void *arg0, s32 arg1) {
    s32 sp0;

    if (target_0206dfc4(arg0, 1U, M2C_FIELD(M2C_FIELD(arg0, void **, 8), s32 *, 0x44) + 0x27, &sp0) == 0) {
        return 0;
    }
    if (sp0 != 0) {
        return 1;
    }
    target_0206b974(((void *)arg0) + 0x50, arg1, 0x20);
    if (target_0206e0b8(arg0) != 0) {
        return 1;
    }
    return 0;
}

