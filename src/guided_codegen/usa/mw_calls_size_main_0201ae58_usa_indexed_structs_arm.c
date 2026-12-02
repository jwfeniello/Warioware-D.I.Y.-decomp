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


 target_0201856c();
 target_020186dc();
 target_02018744();
 target_02018c00();
 target_0201ae58();
 target_0201aed4();
 target_0201afa8();
 target_0201b050();
 target_0201b554();
 target_0201b9c4();
 target_0201bb20();
 target_0201bd40();
 target_0201be58();
 target_0201bfc8();
 target_0201c0ac();
 target_0201c788();
 target_0201c8e8();
 target_0201ce94();
 target_0201cf28();
 target_0201cf74();
 target_020956d8();
extern s32 target_020199c0();
extern s32 target_0201b97c();
extern s32 target_0201c684();

void main_0201ae58_usa_indexed_structs(u8 *arg0, u32 arg1, u8 arg2, u16 arg3, s32 arg4) {
    u8 *temp_r4;
    s32 temp_ip;
    s8 var_r5;
    u32 temp_r2;
    void *temp_r1;

    if (arg1 >= 0x10U) {
        return;
    }
    temp_ip = arg1 * 0xC;
    temp_r4 = arg0 + 0x1520;
    var_r5 = 1;
    if ((arg2 == *(temp_r4 + temp_ip)) && (arg3 == M2C_FIELD((arg0 + temp_ip), u16 *, 0x1522))) {
        var_r5 = 0;
    }
    temp_r1 = arg0 + temp_ip;
    M2C_FIELD(temp_r1, s8 *, 0x1529) = var_r5;
    *(temp_r4 + temp_ip) = arg2;
    M2C_FIELD(temp_r1, u16 *, 0x1522) = arg3;
    M2C_FIELD(temp_r1, s8 *, 0x1528) = 1;
    temp_r2 = M2C_FIELD(arg0, u32 *, 8);
    if ((temp_r2 != 0) && (arg4 != 0)) {
        target_020956d8(arg4, M2C_FIELD(temp_r1, u32 *, 0x1524), temp_r2, arg3);
    }
}
