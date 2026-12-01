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
 target_02005ba4();
 target_021e7150();
 target_021e787c();
 target_021e7b80();
 target_021e7c8c();
 target_021e8370();
 target_021e8574();
 target_021e896c();
 target_021e9884();
 target_021e9b10();
extern s32 target_021a2c98;
extern s32 target_021a2ca8;
extern s32 target_021a2cb0;

void ov012_021e1a78_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    s16 temp_r2;

    target_02005ba4(((void *)arg0) + 0x285C, 0xD);
    temp_r2 = M2C_FIELD(arg0, s16 *, 0x296A);
    if (target_021a2cb0 == temp_r2) {
        return;
    }
    target_021a2cb0 = (s32) temp_r2;
    target_021e9884(arg0);
}

void ov012_021e2a04_usa_m2c_sweep_sp2p4_byte(void *arg0, void *arg1) {
    u8 temp_lr;

    if (target_021a2ca8 == M2C_FIELD(arg1, u8 *, 0xBC)) {
        return;
    }
    M2C_FIELD(arg0, s32 *, 0x1E7FC) = (s32) target_021a2ca8;
    temp_lr = M2C_FIELD(arg1, u8 *, 0xBC);
    target_021a2ca8 = (s32) temp_lr;
    target_021a2c98 = temp_lr - 1;
    target_02005ba4(((void *)arg0) + 0x285C, 0xE);
    if (M2C_FIELD(arg0, s32 *, 0x1E800) == -1) {
        target_021e7150(arg0);
        target_021e787c(arg0);
        target_021e7b80(arg0);
        target_021e7c8c(arg0);
        M2C_FIELD(arg0, s32 *, 0x1E814) = 1;
    }
    target_021e8370(arg0, 0);
    target_021e896c(arg0, target_021a2ca8 - 1, 0);
    target_021e8574(arg0);
    target_021e9b10(arg0);
}

