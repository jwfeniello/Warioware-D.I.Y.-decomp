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


 target_0209252c();
 target_020929a8();
 target_020929f4();
 target_02092a04();
 target_02092a78();
 target_02092a88();
 target_02092af4();
void target_02092b50();
void target_02092b68();
void target_02092bd4();
void target_02092bec();

void main_02092bb8_usa_m2c(s16 arg0) {
    target_02092af4(arg0, (void *)0x027FFFE0, target_02092bd4);
}

void main_02092af4_usa_m2c(s16 arg0, void *arg1, void (*arg2)()) {
    target_02092a88(arg0, arg1, arg2, 0);
}

void main_02092b04_usa_m2c(s32 arg0) {
    target_02092a04(arg0, (void *)0x027FFFE8, target_02092b68, 1);
}

void main_020925e4_usa_m2c(void) {
    target_0209252c(3);
}

void main_020929f4_usa_m2c(s16 arg0, void *arg1, void (*arg2)()) {
    target_020929a8(arg0, arg1, arg2, 0);
}

void main_02092b80_usa_m2c(s16 arg0) {
    target_020929f4(arg0, (void *)0x027FFFE0, target_02092bd4);
}

void main_02092604_usa_m2c(void) {
    target_0209252c(5);
}

void main_02092624_usa_m2c(void) {
    target_0209252c(7);
}

void main_020925f4_usa_m2c(void) {
    target_0209252c(4);
}

void main_020925c4_usa_m2c(void) {
    target_0209252c(1);
}

void main_02092b30_usa_m2c(s16 arg0) {
    target_02092a88(arg0, (void *)0x027FFFE8, target_02092b50, 1);
}

void main_020925d4_usa_m2c(void) {
    target_0209252c(2);
}

void main_02092614_usa_m2c(void) {
    target_0209252c(6);
}

void main_02092a78_usa_m2c(s32 arg0, void *arg1, void (*arg2)()) {
    target_02092a04(arg0, arg1, arg2, 0);
}

void main_020925b4_usa_m2c(void) {
    target_0209252c(0);
}

void main_02092b9c_usa_m2c(s32 arg0) {
    target_02092a78(arg0, (void *)0x027FFFE0, target_02092bec);
}

