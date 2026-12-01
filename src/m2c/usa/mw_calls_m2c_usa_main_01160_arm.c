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


 target_02021ac4();
 target_02021ae8();
 target_02021dd0();
 target_02021df4();
 target_02021e3c();
 target_02021ea0();
 target_02021eec();
 target_02021f44();
 target_02021f9c();
 target_02021ff4();
 target_02022044();
 target_020221b8();
 target_0202220c();
 target_02022258();
 target_02022294();
 target_020222e8();
 target_02022360();
 target_020223b4();
 target_02023c64();
 target_02026748();

void main_020266b4_usa_m2c(s32 *arg0) {
    target_020221b8(*arg0);
}

void main_02026624_usa_m2c(s32 *arg0) {
    target_02021eec(*arg0);
}

void main_020266c4_usa_m2c(s32 *arg0) {
    target_0202220c(*arg0);
}

void main_02026614_usa_m2c(s32 *arg0) {
    target_02021ea0(*arg0);
}

void main_02026664_usa_m2c(s32 *arg0) {
    target_02022044(*arg0);
}

void main_020266d4_usa_m2c(s32 *arg0) {
    target_02022258(*arg0);
}

s32 main_02026544_usa_m2c(void **arg0) {
    if (M2C_FIELD(*arg0, s32 *, 0xF9C) != 0) {
        return 1;
    }
    return 0;
}

void main_020267e0_usa_m2c(s32 *arg0) {
    target_020223b4(*arg0);
}

void main_02026604_usa_m2c(s32 *arg0) {
    target_02021e3c(*arg0);
}

void main_02026574_usa_m2c(s32 *arg0) {
    target_02023c64(*arg0);
}

void main_02026634_usa_m2c(s32 *arg0) {
    target_02021f44(*arg0);
}

void main_02026654_usa_m2c(s32 *arg0) {
    target_02021ff4(*arg0);
}

void main_02026738_usa_m2c(void **arg0) {
    target_02026748(*arg0);
}

void main_02026534_usa_m2c(s32 *arg0) {
    target_02021ac4(*arg0);
}

void main_020266e4_usa_m2c(s32 *arg0) {
    target_02022294(*arg0);
}

void main_020265b0_usa_m2c(s32 *arg0) {
    target_02021df4(*arg0);
}

void main_02026594_usa_m2c(s32 *arg0) {
    target_02021dd0(*arg0);
}

void main_02026644_usa_m2c(s32 *arg0) {
    target_02021f9c(*arg0);
}

void main_02026704_usa_m2c(s32 *arg0) {
    target_020222e8(*arg0);
}

void main_020267d0_usa_m2c(s32 *arg0) {
    target_02022360(*arg0);
}

void main_02026584_usa_m2c(s32 *arg0) {
    target_02021ae8(*arg0);
}

