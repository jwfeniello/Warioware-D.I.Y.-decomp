/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OSi_ThreadInfo target_021d4680
#define MemMove target_020a8c64
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

M2C_UNK MemMove();
extern M2C_UNK OSi_ThreadInfo;
extern s32 target_0207e784();

void main_0207df64_usa_m2c_abi_sweep_sp2p4_natural(void) {
    void *temp_r1;

    temp_r1 = M2C_FIELD(M2C_FIELD(&OSi_ThreadInfo, void **, 4), void **, 0xA4);
    if (temp_r1 == NULL) {
        return;
    }
    M2C_FIELD(temp_r1, s8 *, 8) = 0xA;
    M2C_FIELD(temp_r1, s32 *, 0x44) = 0;
}

void main_0207dff0_usa_m2c_abi_sweep_sp2p4_natural(void) {
    void *temp_r1;

    temp_r1 = M2C_FIELD(M2C_FIELD(&OSi_ThreadInfo, void **, 4), void **, 0xA4);
    if (temp_r1 == NULL) {
        return;
    }
    M2C_FIELD(temp_r1, void **, 0) = (void *) M2C_FIELD(&OSi_ThreadInfo, void **, 4);
    M2C_FIELD(temp_r1, s8 *, 8) = 0;
    M2C_FIELD(temp_r1, s32 *, 0x44) = 0;
    M2C_FIELD(temp_r1, s32 *, 0x60) = 0;
    M2C_FIELD(temp_r1, s32 *, 0x38) = 0;
}

void main_0207e05c_usa_m2c_abi_sweep_sp2p4_natural(s32 arg0) {
    void *temp_r1;

    temp_r1 = M2C_FIELD(M2C_FIELD(&OSi_ThreadInfo, void **, 4), void **, 0xA4);
    if (temp_r1 != NULL) {
        M2C_FIELD(temp_r1, s32 *, 0x38) = arg0;
    }
}

u32 main_0207e858_usa_m2c_abi_sweep_sp2p4_byte(s16 *arg0, u32 arg1) {
    s16 *temp_r0_2;
    u32 temp_r0;
    u32 temp_r1;
    u32 temp_r4;
    void *temp_r5;

    temp_r5 = M2C_FIELD(M2C_FIELD(&OSi_ThreadInfo, void **, 4), void **, 0xA4);
    if (temp_r5 != NULL) {
        temp_r4 = M2C_FIELD(temp_r5, u32 *, 0x60);
        if (temp_r4 != 0) {
            temp_r0 = target_0207e784(M2C_FIELD(temp_r5, s16 **, 0x5C), temp_r4, arg0, arg1);
            temp_r1 = M2C_FIELD(temp_r5, u32 *, 0x60);
            if (temp_r0 < temp_r1) {
                temp_r0_2 = M2C_FIELD(temp_r5, s16 **, 0x5C);
                MemMove(temp_r0_2, ((void *)temp_r0_2) + temp_r0, temp_r1 - temp_r0);
                M2C_FIELD(temp_r5, u32 *, 0x60) = (u32) (M2C_FIELD(temp_r5, u32 *, 0x60) - temp_r0);
                return 0U;
            }
            M2C_FIELD(temp_r5, u32 *, 0x60) = 0U;
            return temp_r0 - temp_r1;
        }
        return target_0207e784(arg0, arg1, NULL, 0U);
    }
    return 0U;
}

void main_0207e960_usa_m2c_abi_sweep_sp2p4_natural(void) {
    u32 temp_r1;
    void *temp_r4;

    temp_r4 = M2C_FIELD(M2C_FIELD(&OSi_ThreadInfo, void **, 4), void **, 0xA4);
    if (temp_r4 != NULL) {
        temp_r1 = M2C_FIELD(temp_r4, u32 *, 0x60);
        if (temp_r1 != 0) {
            target_0207e784(M2C_FIELD(temp_r4, s16 **, 0x5C), temp_r1, NULL, 0U);
            M2C_FIELD(temp_r4, u32 *, 0x60) = 0U;
        }
    }
}

