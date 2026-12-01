/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
 target_020775b4();

void main_02077d50_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    s32 *temp_r2;
    void *temp_ip;

    temp_ip = M2C_FIELD(arg0, void **, 8);
    temp_r2 = M2C_FIELD(arg0, s32 **, 0xC);
    target_020775b4(arg0, ((void *)temp_r2) + 4, temp_r2, M2C_FIELD(temp_ip, s32 *, 8), M2C_FIELD(temp_ip, s32 *, 4));
}

void main_02077e28_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    s32 *temp_r2;
    void *temp_ip;

    temp_ip = M2C_FIELD(arg0, void **, 8);
    temp_r2 = M2C_FIELD(arg0, s32 **, 0xC);
    target_020775b4(arg0, ((void *)temp_r2) + 4, temp_r2, M2C_FIELD(temp_ip, s32 *, 8), M2C_FIELD(temp_ip, s32 *, 4));
}

void main_02077f30_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    s32 *temp_r2;
    void *temp_ip;

    temp_ip = M2C_FIELD(arg0, void **, 8);
    temp_r2 = M2C_FIELD(arg0, s32 **, 0xC);
    target_020775b4(arg0, ((void *)temp_r2) + 4, temp_r2, M2C_FIELD(temp_ip, s32 *, 0x10), M2C_FIELD(temp_ip, s32 *, 0xC));
}

