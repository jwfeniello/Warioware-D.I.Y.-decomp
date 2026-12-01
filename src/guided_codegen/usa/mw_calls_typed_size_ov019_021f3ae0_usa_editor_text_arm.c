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
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
M2C_UNK * target_0200c3cc();
M2C_UNK target_01ff82f0();
M2C_UNK target_01ff8398();
M2C_UNK target_01ff8488();
M2C_UNK target_0200c034();
M2C_UNK target_0200c05c();
M2C_UNK target_0200ea20();
M2C_UNK target_0202d610();
M2C_UNK target_0202de40();
M2C_UNK target_0203734c();
M2C_UNK target_0208b098();
extern M2C_UNK target_021a0a50;
extern M2C_UNK target_021a2760;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_0220f360;
extern s32 target_021cb850;
s32 target_0202d690();
s32 target_0202d6f8();
s32 target_0202dde8();
s32 target_0202de9c();
s32 target_021f3fd4();
s32 target_021f4abc();
s32 target_021f668c();
s32 target_02206698();
u32 target_021e389c();

M2C_UNK * ov019_021f3ae0_usa_editor_text(void *menu, void *arg1, void *arg2) {
    s32 temp_r0_7;
    u32 temp_r0;
    u32 temp_r0_10;
    u32 temp_r0_2;
    u32 temp_r0_3;
    u32 temp_r0_4;
    u32 temp_r0_5;
    u32 temp_r0_6;
    u32 temp_r0_8;
    u32 temp_r0_9;

    temp_r0 = target_021e389c(target_0202d690(arg1, 0, 4), 0, 7);
    switch (temp_r0) {
case 1: 
        temp_r0_2 = target_021e389c(target_0202d690(arg1, 4, 2), 0, 2);
        switch (temp_r0_2) {
        case 0:
            return target_0200c3cc(&target_021a2760, arg2 + 0x14019B);
        case 1:
            return target_0200c3cc(&target_021a2760, arg2 + 0x14019D);
        default:
            return target_0200c3cc(&target_021a2760, arg2 + 0x14019F);
        }
        break;
    case 2: 
        temp_r0_3 = target_021e389c(target_0202d690(arg1, 4, 8), 0, 2);
        switch (temp_r0_3) {
        case 0:
            if (target_0202d6f8(arg1, 0xC, 8) != 0x41) {
                return target_0200c3cc(&target_021a2760, arg2 + 0x140192);
            }
            return target_0200c3cc(&target_021a2760, 0x140197);
        case 1:
            if (target_0202d6f8(arg1, 0xC, 8) != 0x41) {
                return target_0200c3cc(&target_021a2760, arg2 + 0x140194);
            }
            return target_0200c3cc(&target_021a2760, 0x140198);
        default:
            return target_0200c3cc(&target_021a2760, 0x140196);
        }
        break;
    case 3: 
        temp_r0_4 = target_021e389c(target_0202d690(arg1, 4, 2), 0, 2);
        switch (temp_r0_4) {
        case 0:
            temp_r0_5 = target_021e389c(target_0202d690(arg1, 0x32, 2), 0, 2);
            switch (temp_r0_5) {
            case 0:
                return target_0200c3cc(&target_021a2760, arg2 + 0x140158);
            case 1:
                return target_0200c3cc(&target_021a2760, arg2 + 0x14015A);
            default:
                return target_0200c3cc(&target_021a2760, arg2 + 0x140158);
            }
            break;
        case 1:
            temp_r0_6 = target_021e389c(target_0202d690(arg1, 0x32, 2), 0, 2);
            switch (temp_r0_6) {
            case 0:
                return target_0200c3cc(&target_021a2760, arg2 + 0x14015C);
            case 1:
                return target_0200c3cc(&target_021a2760, arg2 + 0x14015E);
            default:
                return target_0200c3cc(&target_021a2760, arg2 + 0x14015C);
            }
            break;
        default:
            return target_0200c3cc(&target_021a2760, arg2 + 0x140160);
        }
        break;
    case 4: 
        temp_r0_7 = (s32) target_021e389c(target_0202d690(arg1, 0xC, 4), 0, 0xF);
        if ((temp_r0_7 >= 0) && (temp_r0_7 < 0xF)) {
            temp_r0_8 = target_021e389c(target_0202d690(arg1, 0x10, 8), 0, 4);
            switch (temp_r0_8) {
            case 0:
                return target_0200c3cc(&target_021a2760, arg2 + 0x140182);
            case 1:
                return target_0200c3cc(&target_021a2760, arg2 + 0x140184);
            case 2:
                return target_0200c3cc(&target_021a2760, arg2 + 0x140186);
            case 3:
                return target_0200c3cc(&target_021a2760, arg2 + 0x140188);
            default:
                return &target_0220f360;
            }
        } else {
            return &target_0220f360;
        }
        break;
    case 5: 
        temp_r0_9 = target_021e389c(target_0202d690(arg1, 4, 8), 0, 2);
        switch (temp_r0_9) {
        case 0:
            return target_0200c3cc(&target_021a2760, arg2 + 0x140151);
        case 1:
            return target_0200c3cc(&target_021a2760, arg2 + 0x140154);
        default:
            return target_0200c3cc(&target_021a2760, arg2 + 0x140153);
        }
        break;
    case 6: 
        temp_r0_10 = target_021e389c(target_0202d690(arg1, 4, 8), 0, 6);
        switch (temp_r0_10) {
case 0: 
            return target_0200c3cc(&target_021a2760, arg2 + 0x140167);
        case 1: 
            return target_0200c3cc(&target_021a2760, arg2 + 0x140169);
        case 2: 
            return target_0200c3cc(&target_021a2760, arg2 + 0x14016B);
        case 3: 
            return target_0200c3cc(&target_021a2760, arg2 + 0x14016D);
        case 4: 
            return target_0200c3cc(&target_021a2760, arg2 + 0x14016F);
        case 5: 
            return target_0200c3cc(&target_021a2760, arg2 + 0x140171);
        default: 
            return target_0200c3cc(&target_021a2760, 0x140173);
        }
        break;
    case 7: 
        return &target_0220f360;
    default: case 0: 
        return NULL;
    }
}
