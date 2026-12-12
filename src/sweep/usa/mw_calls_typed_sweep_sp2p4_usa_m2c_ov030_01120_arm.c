/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitSetupWindow target_0223e494
/* NAMES END */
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
 target_02229820();
 target_0222de28();
 target_0223d1e0();
 target_0223d248();
 InitSetupWindow();
extern u8 target_02255768;
s32 target_0223c2ec();
void target_02238ce8();
void target_02238e24();

void ov030_02238b6c_usa_m2c_sweep_sp2p4_natural(void) {
    void *sp4;
    s32 temp_r0;
    s32 var_r2;
    void *var_r3;

    M2C_FIELD(&target_02255768, u16 *, 2) = (u16) (M2C_FIELD(&target_02255768, u16 *, 2) + 1);
    if ((u32) M2C_FIELD(&target_02255768, u16 *, 2) < 0x12CU) {
        return;
    }
    target_0223d248();
    temp_r0 = target_0223c2ec(&sp4);
    if (temp_r0 == 0) {
        M2C_FIELD(&target_02255768, u8 *, 0) = 2;
        InitSetupWindow(0xF, 1, 1, -1, 0);
        target_0223d1e0(0x12);
        target_02229820();
        target_0222de28(target_02238e24);
        return;
    }
    var_r2 = 0;
    if (temp_r0 > 0) {
        var_r3 = sp4;
loop_6:
        if (M2C_FIELD(var_r3, u8 *, 0x28) == 2) {
            var_r2 += 1;
            var_r3 += 0x2A;
            if (var_r2 < temp_r0) {
                goto loop_6;
            }
        }
    }
    if (var_r2 == temp_r0) {
        M2C_FIELD(&target_02255768, u8 *, 0) = 3;
        InitSetupWindow(0xE, 1, 1, -1, 0);
        target_0223d1e0(0x12);
        target_02229820();
        target_0222de28(target_02238e24);
        return;
    }
    M2C_FIELD(&target_02255768, u8 *, 0) = 1;
    target_0223d1e0(0xF);
    target_0222de28(target_02238ce8);
}

