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
 target_01ff81fc();
 target_02001c50();
 target_02002878();
 target_02005b70();
 target_0200df2c();
 target_02011b80();
 target_02012898();
 target_0202a3dc();
 target_0202a434();
 target_0202a460();
 target_0202c2e8();
 target_0202c364();
 target_0202c4e0();
 target_0202c52c();
 target_0202c6c4();
 target_0202c7a0();
 target_0202c854();
 target_0203a394();
 target_0203b2e8();
 target_020440cc();
 target_020b6020();
extern M2C_UNK target_020c1b7c;
extern M2C_UNK target_0219f920;
extern M2C_UNK target_021a2d24;
extern M2C_UNK target_021cad24;
s32 target_02007558();
s32 target_0202c4b0();

void main_02039d9c_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    target_020440cc(((void *)arg0) + 0xEDC, M2C_FIELD(arg0, s32 *, 0x118), M2C_FIELD(arg0, s32 *, 0x11C), 0);
}

void main_02039e48_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    u32 temp_r0;
    u32 temp_r0_2;
    u32 temp_r0_3;
    u32 temp_r1;

    target_0200df2c();
    if (M2C_FIELD(arg0, u32 *, 0x170) == 0) {
        return;
    }
    if (M2C_FIELD(arg0, u8 *, 0x188) != 0) {
        if ((s32) M2C_FIELD(arg0, s32 *, 0xC) < 0x3C000) {
            return;
        }
        target_0203a394(arg0);
        return;
    }
    if (target_02007558(&target_0219f920) == 0) {
        return;
    }
    target_02001c50(((void *)arg0) + 0x174, 0);
    temp_r1 = M2C_FIELD(arg0, u32 *, 0x170);
    switch (temp_r1) {
    default:
        break;
    case 1:
        temp_r0 = M2C_FIELD(arg0, u32 *, 0x174);
        switch (temp_r0) {
        case 2:
            M2C_FIELD(arg0, u8 *, 0x188) = 1U;
            break;
        case 0:
            target_0202c2e8(&target_021a2d24);
            break;
        case 1:
            target_0202c364(&target_021a2d24);
            break;
        }
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
        temp_r0_2 = M2C_FIELD(arg0, u32 *, 0x174);
        switch (temp_r0_2) {
        default:
            break;
        case 0:
            if (target_0202c4b0(&target_021a2d24, M2C_FIELD(arg0, s32 *, 0x18C)) == 0) {
                M2C_FIELD(arg0, u8 *, 0x188) = 1U;
            }
            break;
        case 1:
            target_0202c4e0(&target_021a2d24, M2C_FIELD(arg0, s32 *, 0x18C));
            break;
        case 2:
            switch (temp_r1) {
            default:
                break;
            case 2:
                target_0202c52c(&target_021a2d24, 0);
                break;
            case 3:
                target_0202c6c4(&target_021a2d24, 0);
                break;
            case 4:
                target_0202c854(&target_021a2d24, 0);
                break;
            case 5:
                target_0202c52c(&target_021a2d24, 0);
                break;
            case 6:
                target_0202c6c4(&target_021a2d24, 0);
                break;
            case 7:
                target_0202c854(&target_021a2d24, 0);
                break;
            case 8:
                target_0202c7a0(&target_021a2d24, 0);
                break;
            case 9:
                target_0202c52c(&target_021a2d24, 1);
                break;
            case 10:
                target_0202c6c4(&target_021a2d24, 1);
                break;
            case 11:
                target_0202c854(&target_021a2d24, 1);
                break;
            case 12:
                target_0202c52c(&target_021a2d24, 1);
                break;
            case 13:
                target_0202c6c4(&target_021a2d24, 1);
                break;
            case 14:
                target_0202c854(&target_021a2d24, 1);
                break;
            case 15:
                target_0202c7a0(&target_021a2d24, 1);
                break;
            case 16:
                target_0202c52c(&target_021a2d24, 2);
                break;
            case 17:
                target_0202c6c4(&target_021a2d24, 2);
                break;
            case 18:
                target_0202c854(&target_021a2d24, 2);
                break;
            case 19:
                target_0202c52c(&target_021a2d24, 2);
                break;
            case 20:
                target_0202c6c4(&target_021a2d24, 2);
                break;
            case 21:
                target_0202c854(&target_021a2d24, 2);
                break;
            case 22:
                target_0202c7a0(&target_021a2d24, 2);
                break;
            }
            break;
        case 3:
            target_0202c2e8(&target_021a2d24);
            break;
        case 4:
            temp_r0_3 = temp_r1 - 5;
            switch (temp_r0_3) {
            default:
                break;
            case 0:
                target_0202a3dc(&target_021a2d24, 0, M2C_FIELD(&target_021cad24, s32 *, 0xB30), 0);
                break;
            case 1:
                target_0202a460(&target_021a2d24, 0, M2C_FIELD(&target_021cad24, s32 *, 0xB3C), 0);
                break;
            case 2:
                target_0202a434(&target_021a2d24, 0, M2C_FIELD(&target_021cad24, s32 *, 0xB48), 0);
                break;
            case 7:
                target_0202a3dc(&target_021a2d24, 1, M2C_FIELD(&target_021cad24, s32 *, 0xB34), 0);
                break;
            case 8:
                target_0202a460(&target_021a2d24, 1, M2C_FIELD(&target_021cad24, s32 *, 0xB40), 0);
                break;
            case 9:
                target_0202a434(&target_021a2d24, 1, M2C_FIELD(&target_021cad24, s32 *, 0xB4C), 0);
                break;
            case 14:
                target_0202a3dc(&target_021a2d24, 2, M2C_FIELD(&target_021cad24, s32 *, 0xB38), 0);
                break;
            case 15:
                target_0202a460(&target_021a2d24, 2, M2C_FIELD(&target_021cad24, s32 *, 0xB44), 0);
                break;
            case 16:
                target_0202a434(&target_021a2d24, 2, M2C_FIELD(&target_021cad24, s32 *, 0xB50), 0);
                break;
            }
            target_0202c364(&target_021a2d24);
            break;
        case 5:
            M2C_FIELD(arg0, u8 *, 0x188) = 1U;
            break;
        }
        break;
    }
    M2C_FIELD(arg0, s32 *, 0x178) = (s32) (M2C_FIELD(arg0, u32 *, 0x174) + 1);
}

M2C_UNK ** main_0203aa6c_usa_m2c_sweep_sp2p4_byte(M2C_UNK **arg0) {
    *arg0 = &target_020c1b7c;
    target_0203b2e8();
    target_02012898(((void *)arg0) + 0xB360);
    target_02012898(((void *)arg0) + 0xB1F0);
    target_02012898(((void *)arg0) + 0xB080);
    target_02012898(((void *)arg0) + 0xAF10);
    target_02012898(((void *)arg0) + 0xADA0);
    target_02012898(((void *)arg0) + 0xAC30);
    target_020b6020(((void *)arg0) + 0x7870, 0x24, 0x170, target_02012898);
    target_02012898(((void *)arg0) + 0x7700);
    target_020b6020(((void *)arg0) + 0x68A0, 0xA, 0x170, target_02012898);
    target_020b6020(((void *)arg0) + 0x6450, 3, 0x170, target_02012898);
    target_020b6020(((void *)arg0) + 0x6E0, 0x41, 0x170, target_02012898);
    target_02005b70(((void *)arg0) + 0x6D8);
    target_020b6020(((void *)arg0) + 0x138, 0x24, 0x28, target_01ff81fc);
    target_01ff81fc(((void *)arg0) + 0x110);
    target_01ff81fc(((void *)arg0) + 0xE8);
    target_02011b80(arg0);
    return arg0;
}

M2C_UNK ** main_0203ab78_usa_m2c_sweep_sp2p4_byte(M2C_UNK **arg0) {
    *arg0 = &target_020c1b7c;
    target_0203b2e8();
    target_02012898(((void *)arg0) + 0xB360);
    target_02012898(((void *)arg0) + 0xB1F0);
    target_02012898(((void *)arg0) + 0xB080);
    target_02012898(((void *)arg0) + 0xAF10);
    target_02012898(((void *)arg0) + 0xADA0);
    target_02012898(((void *)arg0) + 0xAC30);
    target_020b6020(((void *)arg0) + 0x7870, 0x24, 0x170, target_02012898);
    target_02012898(((void *)arg0) + 0x7700);
    target_020b6020(((void *)arg0) + 0x68A0, 0xA, 0x170, target_02012898);
    target_020b6020(((void *)arg0) + 0x6450, 3, 0x170, target_02012898);
    target_020b6020(((void *)arg0) + 0x6E0, 0x41, 0x170, target_02012898);
    target_02005b70(((void *)arg0) + 0x6D8);
    target_020b6020(((void *)arg0) + 0x138, 0x24, 0x28, target_01ff81fc);
    target_01ff81fc(((void *)arg0) + 0x110);
    target_01ff81fc(((void *)arg0) + 0xE8);
    target_02011b80(arg0);
    target_02002878(arg0);
    return arg0;
}

