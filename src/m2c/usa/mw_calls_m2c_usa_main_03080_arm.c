/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OS_Sleep target_020936b0
#define MemCopyAsm target_020956d8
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


 target_020781d8();
 target_02079c0c();
 target_02079d1c();
 target_0207a060();
 target_0207a324();
 target_02093548();
 target_02093600();
 OS_Sleep();
 MemCopyAsm();
extern M2C_UNK target_020c796c;
extern M2C_UNK target_021cd9b8;
extern M2C_UNK target_021cd9f8;
extern M2C_UNK target_021cdcec;
extern M2C_UNK target_021cddac;
extern s32 target_0207b4c4();
extern s32 target_020c7960;
extern s8 target_021cdb44;
s32 * target_0207aa64();
s32 target_02087284();
u32 target_0207a358();
void target_0207aa90();

void main_0207a804_usa_m2c(void) {
    target_02079c0c();
}

void main_0207b2f8_usa_m2c(s32 arg0) {
    M2C_FIELD(&target_021cdb44, s32 *, 0x3C) = arg0;
}

void main_0207b624_usa_m2c(s32 arg0, s32 arg1, M2C_UNK arg2, s32 arg3) {
    s8 var_r1;

    MemCopyAsm(&target_020c796c, arg0 + 6, 6);
    if (target_02087284(arg0, arg0 + 6, arg1 - 6, arg2, arg3) < 0) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    target_021cdb44 = var_r1;
}

void main_0207a9a8_usa_m2c(u32 *arg0, u32 *arg1) {
    u32 temp_ip;
    u32 temp_r0;

    temp_ip = *arg1;
    temp_r0 = *arg0;
    target_0207a324(((temp_r0 << 0x18) & 0xFF000000) | (((temp_r0 << 8) & 0xFF0000) | ((u8) (temp_r0 >> 0x18) | ((temp_r0 >> 8) & 0xFF00))), ((temp_ip << 0x18) & 0xFF000000) | (((temp_ip << 8) & 0xFF0000) | ((u8) (temp_ip >> 0x18) | ((temp_ip >> 8) & 0xFF00))));
}

void main_0207b038_usa_m2c(void) {
    if (M2C_FIELD(&target_021cdb44, s32 *, 0x24) == 0) {
        target_02093548();
        return;
    }
    OS_Sleep();
}

void main_0207ac30_usa_m2c(void) {
    target_0207a060();
}

s32 main_0207b4c4_usa_m2c(s32 arg0) {
    s32 var_ip;

    var_ip = 1;
    if ((arg0 != -1) && (arg0 != 0x7F000001)) {
        if ((arg0 & M2C_FIELD(&target_021cdb44, s32 *, 0x1C)) != (M2C_FIELD(&target_021cdb44, s32 *, 0x50) & M2C_FIELD(&target_021cdb44, s32 *, 0x1C))) {
            var_ip = 0;
        }
    }
    return var_ip;
}

void main_0207aabc_usa_m2c(void *arg0) {
    s32 var_r2;
    u32 temp_lr;
    u32 temp_lr_2;
    u32 temp_lr_3;
    u32 temp_r6;
    u32 temp_r6_2;

    if (M2C_FIELD(arg0, s32 *, 0xC) == 1) {
        var_r2 = 1;
    } else {
        var_r2 = 0;
    }
    M2C_FIELD(&target_021cd9b8, s32 *, 0x40) = var_r2;
    temp_r6 = M2C_FIELD(arg0, u32 *, 0x10);
    M2C_FIELD(&target_021cd9b8, s32 *, 0x44) = (s32) (((temp_r6 << 0x18) & 0xFF000000) | (((temp_r6 << 8) & 0xFF0000) | ((u8) (temp_r6 >> 0x18) | ((temp_r6 >> 8) & 0xFF00))));
    temp_lr = M2C_FIELD(arg0, u32 *, 0x14);
    M2C_FIELD(&target_021cd9b8, s32 *, 0x48) = (s32) (((temp_lr << 0x18) & 0xFF000000) | (((temp_lr << 8) & 0xFF0000) | ((u8) (temp_lr >> 0x18) | ((temp_lr >> 8) & 0xFF00))));
    temp_lr_2 = M2C_FIELD(arg0, u32 *, 0x18);
    M2C_FIELD(&target_021cd9b8, s32 *, 0x4C) = (s32) (((temp_lr_2 << 0x18) & 0xFF000000) | (((temp_lr_2 << 8) & 0xFF0000) | ((u8) (temp_lr_2 >> 0x18) | ((temp_lr_2 >> 8) & 0xFF00))));
    temp_lr_3 = M2C_FIELD(arg0, u32 *, 0x1C);
    M2C_FIELD(&target_021cd9b8, s32 *, 0x50) = (s32) (((temp_lr_3 << 0x18) & 0xFF000000) | (((temp_lr_3 << 8) & 0xFF0000) | ((u8) (temp_lr_3 >> 0x18) | ((temp_lr_3 >> 8) & 0xFF00))));
    temp_r6_2 = M2C_FIELD(arg0, u32 *, 0x20);
    M2C_FIELD(&target_021cd9b8, s32 *, 0x54) = (s32) (((temp_r6_2 << 0x18) & 0xFF000000) | (((temp_r6_2 << 8) & 0xFF0000) | ((u8) (temp_r6_2 >> 0x18) | ((temp_r6_2 >> 8) & 0xFF00))));
    M2C_FIELD(&target_021cd9b8, s32 *(**)(s32), 0x58) = target_0207aa64;
    M2C_FIELD(&target_021cd9b8, void (**)(void *), 0x5C) = target_0207aa90;
    M2C_FIELD(&target_021cd9b8, s32 *, 0xC) = (s32) M2C_FIELD(arg0, s32 *, 4);
    M2C_FIELD(&target_021cd9b8, s32 *, 4) = (s32) M2C_FIELD(arg0, s32 *, 8);
    M2C_FIELD(&target_021cd9b8, s32 *, 0x60) = 0x40;
    M2C_FIELD(&target_021cd9b8, s32 *, 0x70) = (s32) M2C_FIELD(arg0, s32 *, 0x2C);
    M2C_FIELD(&target_021cd9b8, s32 *, 0x74) = (s32) M2C_FIELD(arg0, s32 *, 0x30);
    target_020781d8(&target_021cd9f8);
}

s32 main_0207b564_usa_m2c(s32 arg0) {
    if ((arg0 & 0xF0000000) == 0xE0000000) {
        return 1;
    }
    return 0;
}

void main_0207b350_usa_m2c(s32 arg0) {
    target_020c7960 = arg0;
    target_02093600(&target_021cddac, arg0);
    target_02093600(&target_021cdcec, arg0);
}

s32 main_0207b504_usa_m2c(s32 arg0) {
    s32 var_r4;

    var_r4 = arg0;
    if (target_0207b4c4() == 0) {
        var_r4 = M2C_FIELD(&target_021cdb44, s32 *, 0x2C);
    }
    return var_r4;
}

void main_0207a810_usa_m2c(void) {
    target_02079d1c();
}

s32 main_0207a970_usa_m2c(void) {
    u32 temp_r0;

    temp_r0 = target_0207a358();
    return ((temp_r0 << 0x18) & 0xFF000000) | (((temp_r0 << 8) & 0xFF0000) | ((u8) (temp_r0 >> 0x18) | ((temp_r0 >> 8) & 0xFF00)));
}

s32 main_0207b528_usa_m2c(s32 arg0) {
    s32 temp_r1;
    s32 var_r4;

    var_r4 = 0;
    if (target_0207b4c4() != 0) {
        temp_r1 = ~M2C_FIELD(&target_021cdb44, s32 *, 0x1C);
        if (temp_r1 == (temp_r1 & arg0)) {
            var_r4 = 1;
        }
    }
    return var_r4;
}

