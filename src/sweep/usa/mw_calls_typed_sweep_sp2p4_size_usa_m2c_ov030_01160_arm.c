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
 target_02229dc8();
 target_02229e60();
 target_0222a254();
 target_0222de28();
 target_0222de38();
 target_0222de74();
 target_02237858();
 target_02242078();
 target_02242388();
 target_02243524();
 target_022438d8();
extern M2C_UNK target_020918d8;
extern M2C_UNK target_022515d4;
extern M2C_UNK target_02255770;
extern u8 target_0225576c;
s32 target_022297dc();
s32 target_0223dcf0();
s32 target_022429bc();
void * target_0223c5d8();
void target_0222e98c();
void target_0223538c();
void target_02239bb0();
void target_0223ae88();

void ov030_022394ac_usa_m2c_sweep_sp2p4_natural_s(void) {
    u32 var_r5;
    u32 var_r5_2;

    if (target_022429bc(1) != 0) {
        return;
    }
    if (target_022429bc(0) != 0) {
        return;
    }
    if (target_0223dcf0() == 0) {
        return;
    }
    if (target_022297dc() == 0) {
        return;
    }
    var_r5 = 0;
    do {
        if (M2C_FIELD((M2C_FIELD(&target_0225576c, void **, 4) + (var_r5 * 4)), s32 *, 4) != 0) {
            target_02242388();
        }
        var_r5 += 1;
    } while (var_r5 < 3U);
    var_r5_2 = 0;
    do {
        if (M2C_FIELD((M2C_FIELD(&target_0225576c, void **, 4) + (var_r5_2 * 4)), s32 *, 0x10) != 0) {
            target_02242388();
        }
        var_r5_2 += 1;
    } while (var_r5_2 < 3U);
    target_0222a254();
    target_02229dc8();
    target_02242078(M2C_FIELD(M2C_FIELD(&target_0225576c, void **, 4), s32 *, 0));
    target_02229e60(&target_022515d4, &target_020918d8);
    target_02243524(1, 1);
    target_02243524(0, 0x14);
    if (M2C_FIELD(M2C_FIELD(&target_0225576c, void **, 4), u8 *, 0x1D) == 2) {
        target_0222de38(0, 0);
        target_0222de28(target_0222e98c);
    } else {
        switch (M2C_FIELD(&target_0225576c, u8 *, 0)) {
        default:
            break;
        case 0:
        case 1:
        case 2:
            target_0222de38(2, 0);
            if (M2C_FIELD(target_0223c5d8(), u8 *, 0xE7) == 0xFF) {
                target_0222de28(target_02239bb0);
            } else {
                target_0222de74(0, 0);
                target_02237858(0);
                target_0222de28(target_0223538c);
            }
            break;
        case 3:
            target_0222de38(2, 1);
            target_0222de28(target_0223ae88);
            break;
        }
    }
    target_022438d8(&target_02255770);
}

