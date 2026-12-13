
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 target_0206b974();
s32 target_0206dfc4();
s32 target_0206e0b8();

s32 main_0206e270_usa_m2c_sweep_sp2p4_byte(void *arg0, M2C_UNK *arg1, M2C_UNK *arg2, s32 arg3) {
    s32 sp0;

    if (target_0206dfc4(arg0, 3, arg3 + 0x27 + M2C_FIELD(M2C_FIELD(arg0, void **, 8), s32 *, 0x44), &sp0) == 0) {
        return 0;
    }
    if (sp0 != 0) {
        return 1;
    }
    target_0206b974(((void *)arg0) + 0x50, arg1, 0x20);
    target_0206b974(((void *)arg0) + 0x50, arg2, arg3);
    if (target_0206e0b8(arg0) != 0) {
        return 1;
    }
    return 0;
}

/* Older version, not used by the build: the current source of this function is src/typed/usa/mw_calls_typed_main_usa_1500_1_arm.c. */
s32 main_0206e358_usa_m2c_sweep_sp2p4_byte(void *arg0, M2C_UNK *arg1, s32 arg2) {
    s32 sp0;

    if (target_0206dfc4(arg0, 5, arg2 + 7 + M2C_FIELD(M2C_FIELD(arg0, void **, 8), s32 *, 0x44), &sp0) == 0) {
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

